// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#define NOMINMAX
#include "teamplayio.h"
#include "../StubLog.h"

#include <windows.h>
#include <string.h>
#include <fstream>
#include <array>
#include <algorithm>
#include <chrono>
#include <mutex>
#include <vector>
#include <nlohmann/json.hpp>

static nlohmann::json settings;
static nlohmann::json persistentState;
static std::recursive_mutex stateMutex;

constexpr uint MAX_BOARDS = 8;
constexpr uint MAX_GROUPS = 8;
constexpr uint MAX_MECHS = 32;
constexpr uint MAX_SPITTERS = 32;
constexpr uint MAX_METERS = 32;

struct CoinMechState {
    bool defined = false;
    uint board = 0;
    uint input = 0;
    uint centsPerCount = 0;
    uint cash = 0;
    uint newCoins = 0;
    int meter = -1;
    bool disabled = false;
    uint disableOutput = 0;
};

struct CoinMeterState {
    bool defined = false;
    uint board = 0;
    uint centsPerCoin = 0;
    int channel = -1;
    uint clicksPerCoin = 1;
    unsigned long long clicks = 0;
};

struct TicketMeterState {
    bool defined = false;
    uint board = 0;
    int output = -1;
    unsigned long long clicks = 0;
};

struct TicketSpitterState {
    bool defined = false;
    uint board = 0;
    int input = -1;
    uint output = 0;
    int meter = -1;
    uint diagnosticTickets = 0;
    bool outOfTickets = false;
};

struct TicketGroupState {
    uint firstSpitter = 0;
    uint spitterCount = 0;
    uint pending = 0;
    unsigned long long awarded = 0;
    unsigned long long dispensed = 0;
    std::chrono::steady_clock::time_point lastUpdate = std::chrono::steady_clock::now();
};

static CoinMechState coinMechs[MAX_BOARDS][MAX_MECHS];
static CoinMeterState coinMeters[MAX_BOARDS][MAX_METERS];
static TicketMeterState ticketMeters[MAX_BOARDS][MAX_METERS];
static TicketSpitterState ticketSpitters[MAX_BOARDS][MAX_SPITTERS];
static TicketGroupState ticketGroups[MAX_BOARDS][MAX_GROUPS];
static uint inputState[MAX_BOARDS] = {};
static uint previousInputState[MAX_BOARDS] = {};
static bool coinGroupDisabled[MAX_GROUPS] = {};
static uint coinGroupDisableThreshold[MAX_GROUPS] = {};
static uint keyboardPlayerCash[4] = {};

static void LoadSettings()
{
    std::ifstream f("teamplay_settings.json");
    if (f.is_open())
    {
        try { settings = nlohmann::json::parse(f); }
        catch (...) { settings = {}; }
    }
}

static void SaveSettings()
{
    std::ofstream f("teamplay_settings.json");
    if (f.is_open())
        f << settings.dump(4);
}

static void LoadPersistentState()
{
    std::ifstream f("teamplay_state.json");
    if (f.is_open()) {
        try { persistentState = nlohmann::json::parse(f); }
        catch (...) { persistentState = nlohmann::json::object(); }
    }
    if (!persistentState.is_object())
        persistentState = nlohmann::json::object();
}

static void SavePersistentState()
{
    std::ofstream f("teamplay_state.json");
    if (f.is_open())
        f << persistentState.dump(4);
}

static void SetSetting(const char* name, long long value)
{
    settings[name] = value;
    SaveSettings();
}

static long long GetSetting(const char* name, long long defaultVal)
{
    if (settings.contains(name) && settings[name].is_number())
        return settings[name].get<long long>();
    return defaultVal;
}

static std::string GetSettingStr(const char* name, const char* defaultVal)
{
    if (settings.contains(name) && settings[name].is_string())
        return settings[name].get<std::string>();
    return defaultVal;
}


static uint availableCash[8] = {};
static uint availablePlays[8] = {};
static uint availableServiceCredits[8] = {};
static uint outputState[8] = {};
static uint defaultOutputs[8] = {};
static FILE* gameLog = nullptr;
static std::once_flag runtimeInitFlag;
static StubLog stubLog("teamplayio.log");

void Log(const char* format, ...);

static bool ValidBoard(uint board) { return board < MAX_BOARDS; }
static bool ValidGroup(uint group) { return group < MAX_GROUPS; }
static bool ValidMech(int index) { return index >= 0 && index < (int)MAX_MECHS; }
static bool ValidMeter(int index) { return index >= 0 && index < (int)MAX_METERS; }
static bool ValidSpitter(uint index) { return index < MAX_SPITTERS; }

static int PlayerFromCashRange(uint board, uint start, uint count)
{
    if (board > 1 || count == 0) return -1;
    if (start == 0) return static_cast<int>(board * 2);
    if (start == 2) return static_cast<int>(board * 2 + 1);
    return -1;
}

static void RecordCoinMeterClick(uint board, int meter, int count)
{
    if (!ValidBoard(board) || !ValidMeter(meter) || count <= 0) return;
    coinMeters[board][meter].clicks += (unsigned long long)count;
    persistentState["coinMeterClicks"][std::to_string(board)][std::to_string(meter)] =
        coinMeters[board][meter].clicks;
}

static void CreditCoin(uint group, uint mechIndex)
{
    if (!ValidBoard(group) || mechIndex >= MAX_MECHS) return;
    CoinMechState& mech = coinMechs[group][mechIndex];
    if (!mech.defined || mech.disabled) return;

    ++mech.newCoins;
    mech.cash += mech.centsPerCount;
    if (ValidMeter(mech.meter))
        RecordCoinMeterClick(mech.board, mech.meter, 1);

    persistentState["coinMechs"][std::to_string(group)][std::to_string(mechIndex)]["cash"] = mech.cash;
    persistentState["lifetimeCoins"] = persistentState.value("lifetimeCoins", 0ULL) + 1ULL;
    persistentState["lifetimeCash"] = persistentState.value("lifetimeCash", 0ULL) + mech.centsPerCount;
    Log("[coin] credited group=%u mech=%u cents=%u cash=%u",
        group, mechIndex, mech.centsPerCount, mech.cash);
}

static void ProcessCoinEdges(uint ioBoard, uint state)
{
    if (!ValidBoard(ioBoard)) return;
    const uint rising = state & ~previousInputState[ioBoard];
    previousInputState[ioBoard] = state;

    // Jumanji exposes one combined front/back input bitfield on board zero.
    // Definitions are arranged as [pricing group][physical mechanism].
    if (ioBoard == 0) {
        for (uint group = 0; group < MAX_BOARDS; ++group) {
            for (uint mechIndex = 0; mechIndex < MAX_MECHS; ++mechIndex) {
                const CoinMechState& mech = coinMechs[group][mechIndex];
                if (!mech.defined || mech.input >= 32) continue;
                if ((rising & (1U << mech.input)) != 0)
                    CreditCoin(group, mechIndex);
            }
        }
    }
    if (rising != 0) SavePersistentState();
}

static void PollKeyboardCoins()
{
    static std::array<bool, 4> wasDown = {};
    bool changed = false;
    for (uint player = 0; player < 4; ++player) {
        const bool down = (GetAsyncKeyState(VK_NUMPAD1 + player) & 0x8000) != 0;
        if (down && !wasDown[player]) {
            const uint board = player / 2;
            const uint start = (player % 2) * 2;
            const CoinMechState& mech = coinMechs[board][start];
            const uint cents = mech.defined ? mech.centsPerCount : 25;
            keyboardPlayerCash[player] += cents;
            coinMechs[board][start].newCoins += 1;
            persistentState["keyboardPlayerCash"][std::to_string(player)] = keyboardPlayerCash[player];
            persistentState["lifetimeCoins"] = persistentState.value("lifetimeCoins", 0ULL) + 1ULL;
            persistentState["lifetimeCash"] = persistentState.value("lifetimeCash", 0ULL) + cents;
            Log("[keyboard coin] player=%u board=%u start=%u cents=%u cash=%u",
                player + 1, board, start, cents, keyboardPlayerCash[player]);
            changed = true;
        }
        wasDown[player] = down;
    }
    if (changed) SavePersistentState();
}

static void DispenseTickets(uint board, uint group, uint count)
{
    if (!ValidBoard(board) || !ValidGroup(group) || count == 0) return;
    TicketGroupState& tg = ticketGroups[board][group];
    tg.dispensed += count;
    if (tg.pending >= count) tg.pending -= count; else tg.pending = 0;

    for (uint i = 0; i < tg.spitterCount; ++i) {
        const uint spitterIndex = tg.firstSpitter + i;
        if (!ValidSpitter(spitterIndex)) break;
        const int meter = ticketSpitters[board][spitterIndex].meter;
        if (ValidMeter(meter)) {
            ticketMeters[board][meter].clicks += count;
            persistentState["ticketMeterClicks"][std::to_string(board)][std::to_string(meter)] =
                ticketMeters[board][meter].clicks;
            break;
        }
    }
    persistentState["ticketGroups"][std::to_string(board)][std::to_string(group)]["pending"] = tg.pending;
    persistentState["ticketGroups"][std::to_string(board)][std::to_string(group)]["dispensed"] = tg.dispensed;
    persistentState["lifetimeTicketsDispensed"] =
        persistentState.value("lifetimeTicketsDispensed", 0ULL) + count;
}

static void UpdateTicketGroup(uint board, uint group)
{
    if (!ValidBoard(board) || !ValidGroup(group)) return;
    TicketGroupState& tg = ticketGroups[board][group];
    if (tg.pending == 0) {
        tg.lastUpdate = std::chrono::steady_clock::now();
        return;
    }
    const std::string mode = GetSettingStr("ticketMode", "instant");
    if (mode != "simulated") {
        DispenseTickets(board, group, tg.pending);
        return;
    }
    const auto now = std::chrono::steady_clock::now();
    const auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(now - tg.lastUpdate).count();
    const uint rate = (uint)std::max<long long>(1, GetSetting("ticketRatePerSecond", 20));
    const uint count = std::min(tg.pending, (uint)((elapsedMs * rate) / 1000));
    if (count != 0) {
        DispenseTickets(board, group, count);
        tg.lastUpdate = now;
        SavePersistentState();
    }
}

// logging helper function
static void InitializeRuntime()
{
    LoadSettings();
    LoadPersistentState();
    for (uint i = 0; i < MAX_BOARDS; ++i) {
        outputState[i] = defaultOutputs[i] = 0;
        inputState[i] = previousInputState[i] =
            (uint)GetSetting(("inputState" + std::to_string(i)).c_str(), GetSetting("inputState", 0x00000400));
        availableCash[i] = (uint)GetSetting("startingCash", 0);
        availablePlays[i] = (uint)GetSetting("startingPlays", 99);
        availableServiceCredits[i] = (uint)GetSetting("startingServiceCredits", 0);
    }
    const auto& savedKeyboardCash = persistentState["keyboardPlayerCash"];
    if (savedKeyboardCash.is_object()) {
        for (uint player = 0; player < 4; ++player)
            keyboardPlayerCash[player] = savedKeyboardCash.value(std::to_string(player), 0U);
    }
}

static void EnsureRuntime()
{
    std::call_once(runtimeInitFlag, InitializeRuntime);
}

void Log(const char* format, ...)
{
    EnsureRuntime();
    char message[2048];
    va_list args;
    va_start(args, format);
    vsnprintf_s(message, sizeof(message), _TRUNCATE, format, args);
    va_end(args);
    stubLog.Write("%s", message);
}


#define TEAMPLAYIO_API __declspec(dllexport)
typedef unsigned int uint;

extern "C" {

    TEAMPLAYIO_API void IO_StartThreads(int isPrimary)
    {
		Log("[IO_StartThreads] isPrimary: %d", isPrimary);
    }

    TEAMPLAYIO_API void IO_EndThread()
    {
    		Log("[IO_EndThread]");
    }

    TEAMPLAYIO_API BOOL IO_IsConnected(uint board)
    {
        // log file spam
		//Log("[IO_IsConnected] board: %u", board);
        return TRUE;
    }

    TEAMPLAYIO_API int IO_GetSerialNumber(uint board)
    {
		Log("[IO_GetSerialNumber] board: %u", board);
        return 1;
    }

    TEAMPLAYIO_API void IO_GetVersion(uint board, char* version)
    {
        EnsureRuntime();
        if (!version)
        {
			Log("[IO_GetVersion] board: %u, version: NULL", board);
            return;
        }
        std::string ver = GetSettingStr("ioVersion", "1.0.0");
		Log("[IO_GetVersion] board: %u, version: %s", board, ver.c_str());
        strcpy(version, ver.c_str());
    }

    TEAMPLAYIO_API void IO_GetHWVersion(uint board, char* version)
    {
        EnsureRuntime();
        if (!version)
        {
            Log("[IO_GetHWVersion] board: %u, version: NULL", board);
            return;
        }
        std::string ver = GetSettingStr("hwVersion", "1.0.0");
        Log("[IO_GetHWVersion] board: %u, version: %s", board, ver.c_str());
        strcpy(version, ver.c_str());
    }

    TEAMPLAYIO_API void IO_GetDeviceInfo(uint board, char* version)
    {
        EnsureRuntime();
        if (!version)
        {
			Log("[IO_GetDeviceInfo] board: %u, version: NULL", board);
            return;
        }
        std::string ver = GetSettingStr("deviceInfo", "1.0.0");
		Log("[IO_GetDeviceInfo] board: %u, version: %s", board, ver.c_str());
        strcpy(version, ver.c_str());
    }

    TEAMPLAYIO_API BOOL IO_IsSecure(unsigned char* source, uint* flags)
    {
        EnsureRuntime();
        // 1U - LowCost
        // 2U - Deluxe
        // 4U - Gen25
        // 8U - Car
        // 16U - Gen275
        // 32U - CECRetro
        if (flags)
        {
            *flags = (uint)GetSetting("hardwareFlags", 1);
			Log("[IO_IsSecure] source: %p, flags: %u", source, *flags);
        }
        else 
        {
            Log("[IO_IsSecure] source: %p, flags: NULL", source);
        }
        return TRUE;
    }

    TEAMPLAYIO_API void IO_GetIPAddress(const char* iface, char* address)
    {
        if (!address)
        {
			Log("[IO_GetIPAddress] iface: %s, address: NULL", iface);
            return;
        }
        strcpy(address, "127.0.0.1");
		Log("[IO_GetIPAddress] iface: %s, address: %s", iface, address);
    }

    TEAMPLAYIO_API void IO_LoadIOBoardStates()
    {
		Log("[IO_LoadIOBoardStates]");
    }

    TEAMPLAYIO_API void IO_SetDefaultPrice(uint price)
    {
		Log("[IO_SetDefaultPrice] price: %u", price);
		SetSetting("defaultPrice", price);
    }

    TEAMPLAYIO_API uint IO_GetDefaultPrice()
    {
        EnsureRuntime();
        uint val = (uint)GetSetting("defaultPrice", 0);
        Log("[IO_GetDefaultPrice] price: %u", val);
        return val;
    }

    TEAMPLAYIO_API void IO_SetSpecialPricing(uint plays, uint price)
    {
		Log("[IO_SetSpecialPricing] plays: %u, price: %u", plays, price);
    }

    TEAMPLAYIO_API void IO_ClearSpecialPricing()
    {
		Log("[IO_ClearSpecialPricing]");
    }

    TEAMPLAYIO_API uint IO_GetSpecialPricingCount()
    {
		Log("[IO_GetSpecialPricingCount]");
        return 0;
    }

    TEAMPLAYIO_API void IO_GetSpecialPricing(uint index, uint* plays, uint* price)
    {
        if (plays) *plays = 0;
        if (price) *price = 0;
        Log(
            "[IO_GetSpecialPricing] index: %u, plays: %u, price: %u",
            index,
            plays ? *plays : 0,
            price ? *price : 0);
    }

    TEAMPLAYIO_API uint IO_GetInputState(uint board)
    {
        /**
     * Input state bitfield for IO_GetInputState()
     *
     * Front screen bits:
     *   0x00000100 (256)   - Menu button
     *   0x00000200 (512)   - Service button
     *   0x00000400 (1024)  - Coin door (1 = closed, 0 = open → triggers intrusion capture)
     *   0x00000800 (2048)  - Coin 1
     *   0x00001000 (4096)  - Coin 2
     *   0x00002000 (8192)  - Coin 3
     *   0x00004000 (16384) - Coin 4
     *   0x00008000 (32768) - Start button
     *
     * Back screen bits:
     *   0x00010000 (65536)   - Menu button
     *   0x00020000 (131072)  - Service button
     *   0x00040000 (262144)  - Coin door
     *   0x00080000 (524288)  - Coin 1
     *   0x00100000 (1048576) - Coin 2
     *   0x00200000 (2097152) - Coin 3
     *   0x00400000 (4194304) - Coin 4
     *   0x00800000 (8388608) - Start button
     *
     */
        //return 0x00000400;
        EnsureRuntime();
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board)) return 0;
        // The stub uses this file as its virtual input panel. Reloading it here
        // allows a launcher or test harness to pulse buttons and coin switches
        // while the game is running.
        LoadSettings();
        const std::string boardKey = "inputState" + std::to_string(board);
        uint val = (uint)GetSetting(boardKey.c_str(), GetSetting("inputState", 0x00000400));
        inputState[board] = val;
        ProcessCoinEdges(board, val);
        // log file spam
        //Log("[IO_GetInputState] board: %u, state: %u", board, val);
        return val;
    }

    TEAMPLAYIO_API void IO_DefineGroups(uint numGroups)
    {
		Log("[IO_DefineGroups] numGroups: %u", numGroups);
    }

    TEAMPLAYIO_API void IO_DefineCoinMeter(uint index, uint board, uint centsPerCoin, int meterChannel, uint meterClicksPerCoin)
    {
		Log("[IO_DefineCoinMeter] index: %u, board: %u, centsPerCoin: %u, meterChannel: %d, meterClicksPerCoin: %u", index, board, centsPerCoin, meterChannel, meterClicksPerCoin);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidMeter((int)index) || !ValidBoard(board)) return;
        CoinMeterState& meter = coinMeters[board][index];
        meter.defined = true;
        meter.board = board;
        meter.centsPerCoin = centsPerCoin;
        meter.channel = meterChannel;
        meter.clicksPerCoin = std::max(1U, meterClicksPerCoin);
        const auto& savedClicks = persistentState["coinMeterClicks"][std::to_string(board)];
        meter.clicks = savedClicks.is_object() ? savedClicks.value(std::to_string(index), 0ULL) : 0ULL;
    }

    TEAMPLAYIO_API void IO_DefineCoinMech(uint index, uint board, uint ioInput, uint centsPerCount, uint cashAvailable, int meter)
    {
		Log("[IO_DefineCoinMech] index: %u, board: %u, ioInput: %u, centsPerCount: %u, cashAvailable: %u, meter: %d", index, board, ioInput, centsPerCount, cashAvailable, meter);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(index) || !ValidMech((int)board) || ioInput >= 32) return;
        CoinMechState& mech = coinMechs[index][board];
        mech.defined = true;
        mech.board = board;
        mech.input = ioInput;
        mech.centsPerCount = centsPerCount;
        mech.meter = meter;
        const auto& saved = persistentState["coinMechs"][std::to_string(index)][std::to_string(board)];
        mech.cash = saved.is_object() ? saved.value("cash", cashAvailable) : cashAvailable;
    }

    TEAMPLAYIO_API void IO_ClickCoinMeter(uint board, int meterChannel, int count)
    {
		Log("[IO_ClickCoinMeter] board: %u, meterChannel: %d, count: %d", board, meterChannel, count);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        for (int i = 0; i < (int)MAX_METERS; ++i) {
            if (coinMeters[board][i].defined && coinMeters[board][i].channel == meterChannel) {
                RecordCoinMeterClick(board, i, count);
                SavePersistentState();
                break;
            }
        }
    }

    TEAMPLAYIO_API void IO_ClickCoinMeterIndex(int index, int count)
    {
		Log("[IO_ClickCoinMeterIndex] index: %d, count: %d", index, count);
    }

    TEAMPLAYIO_API void IO_AddCoinMechToGroup(uint group, uint coinMech)
    {
		Log("[IO_AddCoinMechToGroup] group: %u, coinMech: %u", group, coinMech);
    }

    TEAMPLAYIO_API void IO_DefineTicketMeter(uint meterIndex, uint board, int output, uint duration, uint delay)
    {
		Log("[IO_DefineTicketMeter] meterIndex: %u, board: %u, output: %d, duration: %u, delay: %u", meterIndex, board, output, duration, delay);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidMeter((int)meterIndex) || !ValidBoard(board)) return;
        ticketMeters[board][meterIndex].defined = true;
        ticketMeters[board][meterIndex].board = board;
        ticketMeters[board][meterIndex].output = output;
        const auto& savedClicks = persistentState["ticketMeterClicks"][std::to_string(board)];
        ticketMeters[board][meterIndex].clicks =
            savedClicks.is_object() ? savedClicks.value(std::to_string(meterIndex), 0ULL) : 0ULL;
    }

    TEAMPLAYIO_API void IO_DefineTicketSpitter(uint index, uint board, int input, uint output, BOOL invertInputSwitch, BOOL invertOutput, int meterIndex)
    {
		Log("[IO_DefineTicketSpitter] index: %u, board: %u, input: %d, output: %u, invertInputSwitch: %d, invertOutput: %d, meterIndex: %d", index, board, input, output, invertInputSwitch, invertOutput, meterIndex);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || !ValidSpitter(index)) return;
        TicketSpitterState& spitter = ticketSpitters[board][index];
        spitter.defined = true;
        spitter.board = board;
        spitter.input = input;
        spitter.output = output;
        spitter.meter = meterIndex;
    }

    TEAMPLAYIO_API void IO_DefineTicketGroup(uint board, uint group, uint spitterStart, uint spitterCount)
    {
		Log("[IO_DefineTicketGroup] board: %u, group: %u, spitterStart: %u, spitterCount: %u", board, group, spitterStart, spitterCount);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || !ValidGroup(group)) return;
        TicketGroupState& tg = ticketGroups[board][group];
        tg.firstSpitter = spitterStart;
        tg.spitterCount = std::min(spitterCount, MAX_SPITTERS - std::min(spitterStart, MAX_SPITTERS));
        const auto& saved = persistentState["ticketGroups"][std::to_string(board)][std::to_string(group)];
        if (saved.is_object()) {
            tg.pending = saved.value("pending", 0U);
            tg.awarded = saved.value("awarded", 0ULL);
            tg.dispensed = saved.value("dispensed", 0ULL);
        }
        tg.lastUpdate = std::chrono::steady_clock::now();
    }

    TEAMPLAYIO_API void IO_ClickTicketMeter(uint board, int meterIndex, int count)
    {
		Log("[IO_ClickTicketMeter] board: %u, meterIndex: %d, count: %d", board, meterIndex, count);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidMeter(meterIndex) || count <= 0) return;
        if (!ValidBoard(board)) return;
        ticketMeters[board][meterIndex].clicks += (unsigned long long)count;
        persistentState["ticketMeterClicks"][std::to_string(board)][std::to_string(meterIndex)] =
            ticketMeters[board][meterIndex].clicks;
        SavePersistentState();
    }

    TEAMPLAYIO_API void IO_AddTicketMechToGroup(uint group, uint ticketMech)
    {
		Log("[IO_AddTicketMechToGroup] group: %u, ticketMech: %u", group, ticketMech);
    }

    TEAMPLAYIO_API uint IO_NewCoinCount(uint board, int index)
    {
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        PollKeyboardCoins();
        if (!ValidBoard(board) || !ValidMech(index)) return 0;
        const uint result = coinMechs[board][index].newCoins;
        coinMechs[board][index].newCoins = 0;
        return result;
    }

    TEAMPLAYIO_API BOOL IO_CoinMechSetDisableOutput(uint index, uint ioOutput)
    {
		Log("[IO_CoinMechSetDisableOutput] index: %u, ioOutput: %u", index, ioOutput);
        if (!ValidMech((int)index)) return FALSE;
        for (uint board = 0; board < MAX_BOARDS; ++board)
            coinMechs[board][index].disableOutput = ioOutput;
        return TRUE;
    }

    TEAMPLAYIO_API BOOL IO_CoinMechSetDisable(uint index, BOOL disable)
    {
		Log("[IO_CoinMechSetDisable] index: %u, disable: %d", index, disable);
        if (!ValidMech((int)index)) return FALSE;
        for (uint board = 0; board < MAX_BOARDS; ++board)
            coinMechs[board][index].disabled = disable != FALSE;
        return TRUE;
    }

    TEAMPLAYIO_API BOOL IO_CoinMechIsDisable(uint index)
    {
		Log("[IO_CoinMechIsDisable] index: %u", index);
        if (!ValidMech((int)index)) return FALSE;
        for (uint board = 0; board < MAX_BOARDS; ++board)
            if (coinMechs[board][index].disabled) return TRUE;
        return FALSE;
    }

    TEAMPLAYIO_API uint IO_AvailableCash(uint group)
    {
		Log("[IO_AvailableCash] group: %u", group);
        if (!ValidGroup(group)) return 0;
        return availableCash[group];
    }

    TEAMPLAYIO_API BOOL IO_UseCash(uint board, uint cashAmount, int index)
    {
		Log("[IO_UseCash] board: %u, cashAmount: %u, index: %d", board, cashAmount, index);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || !ValidMech(index)) return FALSE;
        CoinMechState& mech = coinMechs[board][index];
        if (mech.cash < cashAmount) return FALSE;
        mech.cash -= cashAmount;
        persistentState["coinMechs"][std::to_string(board)][std::to_string(index)]["cash"] = mech.cash;
        persistentState["lifetimeCashUsed"] =
            persistentState.value("lifetimeCashUsed", 0ULL) + cashAmount;
        SavePersistentState();
        return TRUE;
    }

    TEAMPLAYIO_API uint IO_CashAvailableRange(uint board, uint start, uint count)
    {
        Log("[IO_CashAvailableRange] board: %u, start: %u, count: %u", board, start, count);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || start >= MAX_MECHS) return 0;
        const uint end = std::min(MAX_MECHS, start + count);
        unsigned long long total = 0;
        for (uint i = start; i < end; ++i) total += coinMechs[board][i].cash;
        const int player = PlayerFromCashRange(board, start, count);
        if (player >= 0) total += keyboardPlayerCash[player];
        return (uint)std::min<unsigned long long>(total, UINT_MAX);
    }

    TEAMPLAYIO_API BOOL IO_UseCashRange(uint board, uint cashAmount, uint start, uint count)
    {
        Log("[IO_UseCashRange] board: %u, cashAmount: %u, start: %u, count: %u",
            board, cashAmount, start, count);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (IO_CashAvailableRange(board, start, count) < cashAmount) return FALSE;
        uint remaining = cashAmount;
        const int player = PlayerFromCashRange(board, start, count);
        if (player >= 0) {
            const uint used = std::min(keyboardPlayerCash[player], remaining);
            keyboardPlayerCash[player] -= used;
            remaining -= used;
            persistentState["keyboardPlayerCash"][std::to_string(player)] = keyboardPlayerCash[player];
        }
        const uint end = std::min(MAX_MECHS, start + count);
        for (uint i = start; i < end && remaining != 0; ++i) {
            CoinMechState& mech = coinMechs[board][i];
            const uint used = std::min(mech.cash, remaining);
            mech.cash -= used;
            remaining -= used;
            persistentState["coinMechs"][std::to_string(board)][std::to_string(i)]["cash"] = mech.cash;
        }
        persistentState["lifetimeCashUsed"] =
            persistentState.value("lifetimeCashUsed", 0ULL) + cashAmount;
        SavePersistentState();
        return TRUE;
    }

    TEAMPLAYIO_API uint IO_AvailablePlays(uint group)
    {
		Log("[IO_AvailablePlays] group: %u", group);
        return ValidGroup(group) ? availablePlays[group] : 0;
    }

    TEAMPLAYIO_API BOOL IO_UsePlays(uint group, uint plays)
    {
		Log("[IO_UsePlays] group: %u, plays: %u", group, plays);
        if (!ValidGroup(group) || availablePlays[group] < plays) return FALSE;
        availablePlays[group] -= plays;
        return TRUE;
    }

    TEAMPLAYIO_API uint IO_AvailableServiceCredits(uint group)
    {
		Log("[IO_AvailableServiceCredits] group: %u", group);
        return ValidGroup(group) ? availableServiceCredits[group] : 0;
    }

    TEAMPLAYIO_API BOOL IO_UseServiceCredits(uint group, uint serviceCredits)
    {
		Log("[IO_UseServiceCredits] group: %u, serviceCredits: %u", group, serviceCredits);
        if (!ValidGroup(group) || availableServiceCredits[group] < serviceCredits) return FALSE;
        availableServiceCredits[group] -= serviceCredits;
        return TRUE;
    }

    TEAMPLAYIO_API BOOL IO_AddServiceCredits(uint group, uint serviceCredits)
    {
		Log("[IO_AddServiceCredits] group: %u, serviceCredits: %u", group, serviceCredits);
        if (!ValidGroup(group)) return FALSE;
        availableServiceCredits[group] += serviceCredits;
        return TRUE;
    }

    TEAMPLAYIO_API BOOL IO_CoinSetDisableOutput(uint group, uint board, uint isOutput)
    {
		Log("[IO_CoinSetDisableOutput] group: %u, board: %u, isOutput: %u", group, board, isOutput);
        return TRUE;
    }

    TEAMPLAYIO_API BOOL IO_CoinSetDisable(uint group, BOOL disable)
    {
		Log("[IO_CoinSetDisable] group: %u, disable: %d", group, disable);
        if (!ValidGroup(group)) return FALSE;
        coinGroupDisabled[group] = disable != FALSE;
        return TRUE;
    }

    TEAMPLAYIO_API BOOL IO_CoinIsDisable(uint group)
    {
		Log("[IO_CoinIsDisable] group: %u", group);
        return ValidGroup(group) && coinGroupDisabled[group] ? TRUE : FALSE;
    }

    TEAMPLAYIO_API BOOL IO_CoinGroupSetDisableThreshold(uint group, uint cashAmount)
    {
		Log("[IO_CoinGroupSetDisableThreshold] group: %u, cashAmount: %u", group, cashAmount);
        if (!ValidGroup(group)) return FALSE;
        coinGroupDisableThreshold[group] = cashAmount;
        return TRUE;
    }

    TEAMPLAYIO_API uint IO_CoinGroupGetDisableThreshold(uint group)
    {
		Log("[IO_CoinGroupGetDisableThreshold] group: %u", group);
        return ValidGroup(group) ? coinGroupDisableThreshold[group] : 0;
    }

    TEAMPLAYIO_API BOOL IO_CoinGroupDebugAddCash(uint group, uint cashAmount)
    {
		Log("[IO_CoinGroupDebugAddCash] group: %u, cashAmount: %u", group, cashAmount);
        if (!ValidGroup(group)) return FALSE;
        availableCash[group] += cashAmount;
        return TRUE;
    }

    TEAMPLAYIO_API void IO_AddSpitterDiagTickets(uint board, uint spitter, uint count)
    {
		Log("[IO_AddSpitterDiagTickets] board: %u, spitter: %u, count: %u", board, spitter, count);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (ValidBoard(board) && ValidSpitter(spitter))
            ticketSpitters[board][spitter].diagnosticTickets += count;
    }

    TEAMPLAYIO_API void IO_ClearAllDiagTickets(uint board)
    {
		Log("[IO_ClearAllDiagTickets] board: %u", board);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board)) return;
        for (auto& spitter : ticketSpitters[board]) spitter.diagnosticTickets = 0;
    }

    TEAMPLAYIO_API BOOL IO_AddTickets(uint board, uint group, uint count)
    {
		Log("[IO_AddTickets] board: %u, group: %u, count: %u", board, group, count);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || !ValidGroup(group)) return FALSE;
        TicketGroupState& tg = ticketGroups[board][group];
        tg.pending += count;
        tg.awarded += count;
        tg.lastUpdate = std::chrono::steady_clock::now();
        persistentState["ticketGroups"][std::to_string(board)][std::to_string(group)]["pending"] = tg.pending;
        persistentState["ticketGroups"][std::to_string(board)][std::to_string(group)]["awarded"] = tg.awarded;
        persistentState["lifetimeTicketsAwarded"] =
            persistentState.value("lifetimeTicketsAwarded", 0ULL) + count;
        UpdateTicketGroup(board, group);
        SavePersistentState();
        return TRUE;
    }

    TEAMPLAYIO_API void IO_ClearTickets(uint board, uint group)
    {
		Log("[IO_ClearTickets] board: %u, group: %u", board, group);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || !ValidGroup(group)) return;
        ticketGroups[board][group].pending = 0;
        persistentState["ticketGroups"][std::to_string(board)][std::to_string(group)]["pending"] = 0;
        SavePersistentState();
    }

    TEAMPLAYIO_API uint IO_TicketsRemaining(uint board, uint group)
    {
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || !ValidGroup(group)) return 0;
        UpdateTicketGroup(board, group);
        return ticketGroups[board][group].pending;
    }

    TEAMPLAYIO_API uint IO_GetSpittersOutOfTickets(uint board, uint group)
    {
		Log("[IO_GetSpittersOutOfTickets] board: %u, group: %u", board, group);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || !ValidGroup(group)) return 0;
        uint mask = 0;
        const TicketGroupState& tg = ticketGroups[board][group];
        for (uint i = 0; i < tg.spitterCount && i < 32; ++i) {
            const uint idx = tg.firstSpitter + i;
            if (ValidSpitter(idx) && ticketSpitters[board][idx].outOfTickets)
                mask |= 1U << i;
        }
        return mask;
    }

    TEAMPLAYIO_API void IO_Output(uint board, uint output, BOOL state)
    {
		Log("[IO_Output] board: %u, output: %u, state: %d", board, output, state);
        if (board >= 8 || output >= 32) return;
        if (state)
            outputState[board] |= (1U << output);
        else
            outputState[board] &= ~(1U << output);
    }

    TEAMPLAYIO_API void IO_WriteOutputs(uint board, uint outputs)
    {
		Log("[IO_WriteOutputs] board: %u, outputs: %u", board, outputs);
        if (board >= 8) return;
        outputState[board] = outputs;
    }

    TEAMPLAYIO_API uint IO_GetOutputs(uint board)
    {
        // log file spam
		//Log("[IO_GetOutputs] board: %u", board);
        if (board >= 8) return 0;
        return outputState[board];
    }

    TEAMPLAYIO_API void IO_SetDefaultOutputs(uint board, uint outputs)
    {
		Log("[IO_SetDefaultOutputs] board: %u, outputs: %u", board, outputs);
        if (board >= 8) return;
        defaultOutputs[board] = outputs;
        outputState[board] = outputs;
    }

    TEAMPLAYIO_API void IO_SetOutputDC(uint board, uint channel, unsigned char dc)
    {
		Log("[IO_SetOutputDC] board: %u, channel: %u, dc: %u", board, channel, dc);
    }

    TEAMPLAYIO_API void IO_SetAmp(uint board, BOOL standby, BOOL mute, unsigned char volume)
    {
		Log("[IO_SetAmp] board: %u, standby: %d, mute: %d, volume: %u", board, standby, mute, volume);
    }

    TEAMPLAYIO_API void IO_PostToSign(const char* msg)
    {
		Log("[IO_PostToSign] msg: %s", msg);
    }

    TEAMPLAYIO_API BOOL IO_DefineCommLink(int portNum, int messageSize, int upstream)
    {
		Log("[IO_DefineCommLink] portNum: %d, messageSize: %d, upstream: %d", portNum, messageSize, upstream);
        return TRUE;
    }

    TEAMPLAYIO_API void IO_CloseCommLink(int upStream)
    {
		Log("[IO_CloseCommLink] upStream: %d", upStream);
    }

    TEAMPLAYIO_API void IO_SendCommMessage(const char* msg, int portNum)
    {
		Log("[IO_SendCommMessage] msg: %s, portNum: %d", msg, portNum);
    }

    TEAMPLAYIO_API BOOL IO_RecvCommMessage(unsigned char* msg, int* portNum)
    {
		Log("[IO_RecvCommMessage] msg: %p, portNum: %p", msg, portNum);
        return FALSE;
    }

    TEAMPLAYIO_API void IO_EnableCommMessageQueue(BOOL enable)
    {
		Log("[IO_EnableCommMessageQueue] enable: %d", enable);
    }

    TEAMPLAYIO_API void IO_EndCommThreads()
    {
		Log("[IO_EndCommThreads]");
    }

    TEAMPLAYIO_API void IO_InitGameLog(int isPrimary)
    {
        Log("[IO_InitGameLog] isPrimary: %d", isPrimary);
        const char* filename = isPrimary ? "teamplayio_primary.log" : "teamplayio_secondary.log";
        fopen_s(&gameLog, filename, "a");
    }

    TEAMPLAYIO_API void IO_Log(const char* text)
    {
		Log("[IO_Log] text: %s", text);
        if (!gameLog) return;

        SYSTEMTIME st;
        GetLocalTime(&st);
        fprintf(gameLog, "[%02d:%02d:%02d.%03d] %s\n",
            st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, text);
        fflush(gameLog);
    }


    TEAMPLAYIO_API void IO_CloseGameLog()
    {
		Log("[IO_CloseGameLog]");
        if (gameLog) { fclose(gameLog); gameLog = nullptr; }
    }

    TEAMPLAYIO_API void IO_GetTimeString(unsigned char* timeStr)
    {
        Log("[IO_GetTimeString]");
        if (!timeStr) return;

        SYSTEMTIME st;
        GetLocalTime(&st);
        sprintf((char*)timeStr, "%02d:%02d:%02d",
            st.wHour, st.wMinute, st.wSecond);
    }

    /* New for Feeding Frenzy
    */

    TEAMPLAYIO_API uint IO_CashAvailable(uint board, int idx) {
        Log("[IO_CashAvailable] board: %u, idx: %d", board, idx);
        std::lock_guard<std::recursive_mutex> lock(stateMutex);
        if (!ValidBoard(board) || !ValidMech(idx)) return 0;
        return coinMechs[board][idx].cash;
    }

    TEAMPLAYIO_API int IO_SpinnerGetCurrentValue(uint spinner)
    {
        Log("[IO_SpinnerGetCurrentValue] spinner: %u", spinner);
        return 0;
    }

    TEAMPLAYIO_API int IO_SpinnerGetAverageValue(uint spinner)
    {
        Log("[IO_SpinnerGetAverageValue] spinner: %u", spinner);
        return 0;
    }

    TEAMPLAYIO_API void IO_SpinnerUpdateDelay(uint updateDelay)
    {
        Log("[IO_SpinnerUpdateDelay] updateDelay: %u", updateDelay);
    }

    TEAMPLAYIO_API void IO_SetTicketDispenserChannels(uint dispenser, int input, uint output, bool invertInputSwitch, int echoIndex)
    {
		Log("[IO_SetTicketDispenserChannels] dispenser: %u, input: %d, output: %u, invertInputSwitch: %d, echoIndex: %d", dispenser, input, output, invertInputSwitch, echoIndex);
    }

    TEAMPLAYIO_API bool IO_AddToTickets(uint count, uint dispenser)
    {
		Log("[IO_AddToTickets] count: %u, dispenser: %u", count, dispenser);
        return true;
    }

    TEAMPLAYIO_API uint IO_TicketsToDispense()
    {
		Log("[IO_TicketsToDispense]");
        return 0;
    }

    TEAMPLAYIO_API void IO_SetTicketEchoChannels()
    {
		Log("[IO_SetTicketEchoChannels]");
    }

    TEAMPLAYIO_API void IO_ClickTicketEcho(int idx, int count)
    {
		Log("[IO_ClickTicketEcho] idx: %d, count: %d", idx, count);
    }

    /**
    * 0 - Anchor
    * 1 - Benchmark
    */
    TEAMPLAYIO_API bool IO_DefineSerialSign(int portNum, int signType)
    {
		Log("[IO_DefineSerialSign] portNum: %d, signType: %d", portNum, signType);
        return true;
    }

} // extern "C"



BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
    }
    else if (ul_reason_for_call == DLL_PROCESS_DETACH)
    {
        if (gameLog) {
            fclose(gameLog);
            gameLog = nullptr;
        }
        stubLog.Close();
    }
    return TRUE;
}
