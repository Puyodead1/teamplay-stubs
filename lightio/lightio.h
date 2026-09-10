// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#pragma once
#include <Windows.h>

#ifdef LIGHTIO_EXPORTS
#define LIGHTIO_API __declspec(dllexport)
#else
#define LIGHTIO_API __declspec(dllimport)
#endif

typedef unsigned int uint;

extern "C" {
LIGHTIO_API int LightInit(int version, const char *filepath);
LIGHTIO_API int LightShutdown();
LIGHTIO_API int LightGetLightBoardCount();
LIGHTIO_API int LightSetPortLengths(uint lightBoard, int port1Len, int port2Len,
                                    int port3Len, int port4Len, int port5Len,
                                    int port6Len, int port7Len, int port8Len);
LIGHTIO_API int LightPlay(uint lightBoard, uint slot, int showId, int argCount,
                          const unsigned char *args);
LIGHTIO_API int LightStop(uint lightBoard, uint slot);
LIGHTIO_API int LightPause(uint lightBoard, uint slot);
LIGHTIO_API int LightResume(uint lightBoard, uint slot);
LIGHTIO_API int LightStopAll(uint lightBoard);
LIGHTIO_API int LightPauseAll(uint lightBoard);
LIGHTIO_API int LightResumeAll(uint lightBoard);
LIGHTIO_API int LightVersion(uint lightBoard);
} // extern "C"
