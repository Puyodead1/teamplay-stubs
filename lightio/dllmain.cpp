// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#define NOMINMAX
#include "lightio.h"
#include "../StubLog.h"

#include <algorithm>
#include <array>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

constexpr uint MAX_LIGHT_BOARDS = 8;
constexpr uint MAX_LIGHT_SLOTS = 256;

enum class SlotStatus { Stopped, Playing, Paused };

struct LightSlotState
{
    SlotStatus status = SlotStatus::Stopped;
    int showId = 0;
    std::vector<unsigned char> args;
};

struct LightBoardState
{
    std::array<int, 8> portLengths = {};
    std::array<LightSlotState, MAX_LIGHT_SLOTS> slots;
};

static StubLog stubLog("lightio.log");
static std::mutex stateMutex;
static std::array<LightBoardState, MAX_LIGHT_BOARDS> boards;
static bool initialized = false;

static bool ValidBoard(uint board) { return board < MAX_LIGHT_BOARDS; }
static bool ValidSlot(uint slot) { return slot < MAX_LIGHT_SLOTS; }

static std::string FormatBytes(const unsigned char* args, int argCount)
{
    if (!args || argCount <= 0) return "[]";
    const int shown = std::min(argCount, 64);
    static const char hex[] = "0123456789ABCDEF";
    std::string result;
    result.reserve(static_cast<size_t>(shown) * 3 + 8);
    result.push_back('[');
    for (int i = 0; i < shown; ++i) {
        if (i != 0) result.push_back(' ');
        result.push_back(hex[args[i] >> 4]);
        result.push_back(hex[args[i] & 0x0F]);
    }
    if (shown < argCount) result += " ...";
    result.push_back(']');
    return result;
}

#define LIGHTIO_API __declspec(dllexport)

extern "C" {

    LIGHTIO_API int LightInit(int version, const char* filepath)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        initialized = true;
        stubLog.Write("[LightInit] version=%d filepath=\"%s\"",
            version, filepath ? filepath : "");
        return 0;
    }

    LIGHTIO_API int LightShutdown()
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        initialized = false;
        for (auto& board : boards)
            for (auto& slot : board.slots)
                slot = {};
        stubLog.Write("[LightShutdown]");
        stubLog.Close();
        return 0;
    }

    LIGHTIO_API int LightGetLightBoardCount()
    {
        // No physical or virtual lighting is exposed. Calls are still tracked
        // safely in case the game invokes the API unconditionally.
        return 0;
    }

    LIGHTIO_API int LightSetPortLengths(uint lightBoard,
        int port1Len, int port2Len, int port3Len, int port4Len,
        int port5Len, int port6Len, int port7Len, int port8Len)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if (!ValidBoard(lightBoard)) {
            stubLog.Write("[LightSetPortLengths] invalid board=%u", lightBoard);
            return -1;
        }
        boards[lightBoard].portLengths =
            { port1Len, port2Len, port3Len, port4Len, port5Len, port6Len, port7Len, port8Len };
        stubLog.Write("[LightSetPortLengths] board=%u lengths=[%d,%d,%d,%d,%d,%d,%d,%d]",
            lightBoard, port1Len, port2Len, port3Len, port4Len,
            port5Len, port6Len, port7Len, port8Len);
        return 0;
    }

    LIGHTIO_API int LightPlay(uint lightBoard, uint slot, int showId, int argCount, const unsigned char* args)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if (!ValidBoard(lightBoard) || !ValidSlot(slot) || argCount < 0 || argCount > 4096 ||
            (argCount != 0 && !args)) {
            stubLog.Write("[LightPlay] invalid board=%u slot=%u showId=%d argCount=%d args=%p",
                lightBoard, slot, showId, argCount, args);
            return -1;
        }

        LightSlotState& state = boards[lightBoard].slots[slot];
        state.status = SlotStatus::Playing;
        state.showId = showId;
        if (argCount == 0)
            state.args.clear();
        else
            state.args.assign(args, args + argCount);
        const std::string formattedArgs = FormatBytes(args, argCount);
        stubLog.Write("[LightPlay] board=%u slot=%u showId=%d argCount=%d args=%s",
            lightBoard, slot, showId, argCount, formattedArgs.c_str());
        return 0;
    }

    LIGHTIO_API int LightStop(uint lightBoard, uint slot)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if (!ValidBoard(lightBoard) || !ValidSlot(slot)) return -1;
        boards[lightBoard].slots[slot].status = SlotStatus::Stopped;
        stubLog.Write("[LightStop] board=%u slot=%u", lightBoard, slot);
        return 0;
    }

    LIGHTIO_API int LightPause(uint lightBoard, uint slot)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if (!ValidBoard(lightBoard) || !ValidSlot(slot)) return -1;
        boards[lightBoard].slots[slot].status = SlotStatus::Paused;
        stubLog.Write("[LightPause] board=%u slot=%u", lightBoard, slot);
        return 0;
    }

    LIGHTIO_API int LightResume(uint lightBoard, uint slot)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if (!ValidBoard(lightBoard) || !ValidSlot(slot)) return -1;
        boards[lightBoard].slots[slot].status = SlotStatus::Playing;
        stubLog.Write("[LightResume] board=%u slot=%u", lightBoard, slot);
        return 0;
    }

    LIGHTIO_API int LightStopAll(uint lightBoard)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if (!ValidBoard(lightBoard)) return -1;
        for (auto& slot : boards[lightBoard].slots) slot.status = SlotStatus::Stopped;
        stubLog.Write("[LightStopAll] board=%u", lightBoard);
        return 0;
    }

    LIGHTIO_API int LightPauseAll(uint lightBoard)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if (!ValidBoard(lightBoard)) return -1;
        for (auto& slot : boards[lightBoard].slots)
            if (slot.status == SlotStatus::Playing) slot.status = SlotStatus::Paused;
        stubLog.Write("[LightPauseAll] board=%u", lightBoard);
        return 0;
    }

    LIGHTIO_API int LightResumeAll(uint lightBoard)
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if (!ValidBoard(lightBoard)) return -1;
        for (auto& slot : boards[lightBoard].slots)
            if (slot.status == SlotStatus::Paused) slot.status = SlotStatus::Playing;
        stubLog.Write("[LightResumeAll] board=%u", lightBoard);
        return 0;
    }

    LIGHTIO_API int LightVersion(uint lightBoard)
    {
        if (!ValidBoard(lightBoard)) {
            stubLog.Write("[LightVersion] invalid board=%u", lightBoard);
            return 0;
        }
        stubLog.Write("[LightVersion] board=%u result=1", lightBoard);
        return 1;
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
        DisableThreadLibraryCalls(module);
    return TRUE;
}
