// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#pragma once
#include <Windows.h>
#include <cstdint>

#ifdef LINKIO_EXPORTS
#define LINKIO_API __declspec(dllexport)
#else
#define LINKIO_API __declspec(dllimport)
#endif

typedef unsigned int uint;

extern "C" {
LINKIO_API void Link_Init(uint gameId, uint subId, uint linkId, char *path);
LINKIO_API void Link_Shutdown();
LINKIO_API int Link_GetLinkedCount();
LINKIO_API int Link_GetLinkedInfo(int index, uint *linkId, char *ip);
LINKIO_API int Link_GetLeadIP(char *ip);
LINKIO_API void Link_SendMessageAll(char *message);
LINKIO_API void Link_SendMessage(uint linkId, char *message);
LINKIO_API void Link_GetMessage(uint *linkId, char *message);
LINKIO_API int Link_GetStatus(int index);
} // extern "C"
