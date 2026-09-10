// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#define NOMINMAX
#include "../StubLog.h"
#include "touchio.h"

static StubLog stubLog("touchio.log");
static bool initialized = false;

extern "C" {

TOUCHIO_API int TouchInit(int mode, int hw) {
  initialized = true;
  stubLog.Write("[TouchInit] mode=%u hw=%d", mode, hw);
  return 0;
}

TOUCHIO_API int TouchShutdown() {
  initialized = false;
  stubLog.Write("[TouchShutdown]");
  stubLog.Close();
  return 0;
}

TOUCHIO_API int TouchGetCount() {
  stubLog.Write("[TouchGetCount]");
  return 0;
}

TOUCHIO_API int TouchGetPosition(uint index, int *x, int *y) {
  if (!initialized) {

    stubLog.Write("[TouchGetPosition] index=%u; Not initialized", index);
    return 1;
  }
  stubLog.Write("[TouchGetPosition] index=%u", index);
  POINT p;
  GetCursorPos(&p);
  *x = p.x;
  *y = p.y;
  return 0;
}

TOUCHIO_API ulong TouchGetUsbPath(uint index) {
  stubLog.Write("[TouchGetUsbPath] index=%u", index);
  return 0;
}

} // extern "C"

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH)
    DisableThreadLibraryCalls(module);
  return TRUE;
}
