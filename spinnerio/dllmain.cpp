// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#define NOMINMAX
#include "spinnerio.h"
#include "../StubLog.h"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <mutex>
#include <nlohmann/json.hpp>

static StubLog stubLog("spinnerio.log");
static std::once_flag runtimeInitFlag;
static int spinnerCount = 0;
static uint updateDelayMs = 0;
static bool initialized = false;

static void InitializeRuntime()
{
    std::ifstream file("spinner_settings.json");
    if (!file.is_open()) return;

    try {
        const nlohmann::json settings = nlohmann::json::parse(file);
        spinnerCount = std::clamp(settings.value("spinnerCount", 0), 0, 32);
    }
    catch (...) {
        stubLog.Write("[settings] spinner_settings.json is invalid; using spinnerCount=0");
        spinnerCount = 0;
    }
}

static void EnsureRuntime()
{
    std::call_once(runtimeInitFlag, InitializeRuntime);
}

#define SPINNERIO_API __declspec(dllexport)

extern "C" {

    SPINNERIO_API int SpinnerInit(uint updateDelay)
    {
        EnsureRuntime();
        updateDelayMs = updateDelay;
        initialized = true;
        stubLog.Write("[SpinnerInit] updateDelay=%u spinnerCount=%d", updateDelay, spinnerCount);
        return 0;
    }

    SPINNERIO_API int SpinnerShutdown()
    {
        EnsureRuntime();
        initialized = false;
        stubLog.Write("[SpinnerShutdown]");
        stubLog.Close();
        return 0;
    }

    SPINNERIO_API int SpinnerGetCount()
    {
        EnsureRuntime();
        stubLog.Write("[SpinnerGetCount] result=%d", spinnerCount);
        return spinnerCount;
    }

    SPINNERIO_API int SpinnerGetCurrentValue(uint spinner)
    {
        EnsureRuntime();
        if (spinner >= static_cast<uint>(spinnerCount)) return 0;
        return 0;
    }

    SPINNERIO_API int SpinnerGetAverageValue(uint spinner)
    {
        EnsureRuntime();
        if (spinner >= static_cast<uint>(spinnerCount)) return 0;
        return 0;
    }

    SPINNERIO_API std::uint64_t SpinnerGetUsbPath(uint spinner)
    {
        EnsureRuntime();
        const std::uint64_t result =
            spinner < static_cast<uint>(spinnerCount) ? static_cast<std::uint64_t>(spinner + 1) : 0;
        stubLog.Write("[SpinnerGetUsbPath] spinner=%u result=%llu",
            spinner, static_cast<unsigned long long>(result));
        return result;
    }

    SPINNERIO_API void SpinnerSetDebugCounter()
    {
        EnsureRuntime();
        stubLog.Write("[SpinnerSetDebugCounter] ignored by virtual stub");
    }

    SPINNERIO_API void SpinnerForceReset()
    {
        EnsureRuntime();
        stubLog.Write("[SpinnerForceReset] updateDelay=%u initialized=%d", updateDelayMs, initialized ? 1 : 0);
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
        DisableThreadLibraryCalls(module);
    return TRUE;
}
