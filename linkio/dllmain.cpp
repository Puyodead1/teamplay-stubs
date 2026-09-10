// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#define NOMINMAX
#include "../StubLog.h"
#include "linkio.h"

static StubLog stubLog("linkio.log");
static bool initialized = false;

#define LINKIO_API __declspec(dllexport)

extern "C" {

LINKIO_API void Link_Init(uint gameId, uint subId, uint linkId, char *path) {
  initialized = true;
  stubLog.Write("[LinkInit] gameId=%u subId=%u linkId=%u path=%s", gameId,
                subId, linkId, path);
}

LINKIO_API void Link_Shutdown() {
  initialized = false;
  stubLog.Write("[LinkShutdown]");
  stubLog.Close();
}

LINKIO_API int Link_GetLinkedCount() {
  if (!initialized) {
    stubLog.Write("[LinkGetLinkedCount] Not initialized");
    return -1;
  }
  stubLog.Write("[LinkGetLinkedCount]");
  return 0;
}

LINKIO_API int Link_GetLinkedInfo(int index, uint *linkId, char *ip) {
  if (!initialized) {
    stubLog.Write("[LinkGetLinkedInfo] Not initialized");
    return -1;
  }
  if (!linkId || !ip) {
    stubLog.Write("[LinkGetLinkedInfo] index=%d; Invalid parameters", index);
    return -1;
  }
  stubLog.Write("[LinkGetLinkedInfo] index=%d", index);

  *linkId = 123;
  strcpy_s(ip, 128, "192.168.1.100");

  return 0;
}

LINKIO_API int Link_GetLeadIP(char *ip) {
  if (!initialized) {
    stubLog.Write("[LinkGetLeadIP] Not initialized");
    return -1;
  }

  if (!ip) {
    stubLog.Write("[LinkGetLeadIP] Invalid parameters");
    return -1;
  }

  strcpy_s(ip, 128, "192.168.1.2");

  return 0;
}

LINKIO_API void Link_SendMessageAll(char *message) {
  if (!initialized) {
    stubLog.Write("[LinkSendMessageAll] Not initialized");
    return;
  }

  if (!message) {
    stubLog.Write("[LinkSendMessageAll] Invalid parameters");
    return;
  }
  stubLog.Write("[LinkSendMessageAll] message=%s", message);
}

LINKIO_API void Link_SendMessage(uint linkId, char *message) {
  if (!initialized) {
    stubLog.Write("[LinkSendMessage] linkId:%d; Not initialized", linkId);
    return;
  }

  if (!message) {
    stubLog.Write("[LinkSendMessage] linkId:%d; Invalid parameters", linkId);
    return;
  }
  stubLog.Write("[LinkSendMessage] linkId:%d; message=%s", linkId, message);
}

LINKIO_API void Link_GetMessage(uint *linkId, char *message) {
  if (!linkId || !message) {
    stubLog.Write("[Link_GetMessage] Invalid parameters");
    return;
  }
  // stubLog.Write("[Link_GetMessage]"); // spammy

  // send empty string
  message[0] = '\0';
}

LINKIO_API int Link_GetStatus(int index) {
  // 0 - Not Connected
  // 1 - Waiting
  // 2 - Waiting
  // 3 - Waiting
  // 4 - Connected
  return 0;
}
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH)
    DisableThreadLibraryCalls(module);
  return TRUE;
}
