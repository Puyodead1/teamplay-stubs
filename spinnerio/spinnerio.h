// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#pragma once
#include <Windows.h>
#include <cstdint>

#ifdef SPINNERIO_EXPORTS
#define SPINNERIO_API __declspec(dllexport)
#else
#define SPINNERIO_API __declspec(dllimport)
#endif

typedef unsigned int uint;

extern "C" {
	SPINNERIO_API int SpinnerInit(uint updateDelay);
	SPINNERIO_API int SpinnerShutdown();
	SPINNERIO_API int SpinnerGetCount();
	SPINNERIO_API int SpinnerGetCurrentValue(uint spinner);
	SPINNERIO_API int SpinnerGetAverageValue(uint spinner);
	SPINNERIO_API std::uint64_t SpinnerGetUsbPath(uint spinner);
	SPINNERIO_API void SpinnerSetDebugCounter();
	SPINNERIO_API void SpinnerForceReset();
} // extern "C" 
