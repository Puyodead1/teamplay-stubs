// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#define NOMINMAX
#include "../StubLog.h"
#include "wheelio.h"

static StubLog stubLog("wheelio.log");
static bool initialized = false;

#define WHEELIO_API __declspec(dllexport)

extern "C" {

WHEELIO_API int WheelInit(int timeout) {
  initialized = true;
  stubLog.Write("[WheelInit] timeout=%d");
  return 0;
}

WHEELIO_API int WheelShutdown() {
  initialized = false;
  stubLog.Write("[WheelShutdown]");
  stubLog.Close();
  return 0;
}

WHEELIO_API int WheelGetCount() {
  stubLog.Write("[WheelGetCount]");
  return 0;
}

WHEELIO_API void WheelUseRaw(int wheel) {
  stubLog.Write("[WheelUseRaw] wheel=%d", wheel);
}

WHEELIO_API void WheelUseAngle(int wheel) {
  stubLog.Write("[WheelUseAngle] wheel=%d", wheel);
}

WHEELIO_API void WheelUseDelta(int wheel, int delta) {
  stubLog.Write("[WheelUseDelta] wheel=%d, delta=%d", wheel, delta);
}

WHEELIO_API void WheelGetVersion(int wheel, char *version) {
  stubLog.Write("[WheelGetVersion] wheel=%d", wheel);
  strcpy_s(version, 64, "1.0.0");
}

WHEELIO_API int WheelGetAngle(int wheel) {
  stubLog.Write("[WheelGetAngle] wheel=%d", wheel);
  return 0;
}

WHEELIO_API float WheelGetAngleSignal(int wheel, int *signal) {
  stubLog.Write("[WheelGetAngleSignal] wheel=%d", wheel);
  *signal = 0;
  return 0.0f;
}

WHEELIO_API int SignGetCount() {
  stubLog.Write("[SignGetCount]");
  return 0;
}

WHEELIO_API void SignGetVersion(int sign, char *version) {
  stubLog.Write("[SignGetVersion] sign=%d", sign);
  strcpy_s(version, 64, "1.0.0");
}

WHEELIO_API int SignNum(int sign, int num) {
  stubLog.Write("[SignNum] sign=%d, num=%d", sign, num);
  return 0;
}

WHEELIO_API int SignNumz(int sign, int num) {
  stubLog.Write("[SignNumz] sign=%d, num=%d", sign, num);
  return 0;
}

WHEELIO_API int SignText(int sign, char *text) {
  stubLog.Write("[SignText] sign=%d, text=%s", sign, text);
  return 0;
}

WHEELIO_API int BigSignGetCount() {
  stubLog.Write("[BigSignGetCount]");
  return 0;
}

WHEELIO_API void BigSignGetVersion(int sign, char *version) {
  initialized = false;
  stubLog.Write("[BigSignGetVersion] sign=%d", sign);
  strcpy_s(version, 64, "1.0.0");
}

WHEELIO_API int BigSignNum(int sign, int num) {
  stubLog.Write("[BigSignNum] sign=%d, num=%d", sign, num);
  return 0;
}

WHEELIO_API int BigSignNumz(int sign, int num) {
  initialized = false;
  stubLog.Write("[BigSignNumz] sign=%d, num=%d", sign, num);
  return 0;
}

WHEELIO_API int BigSignText(int sign, char *text) {
  initialized = false;
  stubLog.Write("[BigSignText] sign=%d, text=%s", sign, text);
  return 0;
}

WHEELIO_API int OptoGetCount() {
  stubLog.Write("[OptoGetCount]");
  return 1;
}

WHEELIO_API void OptoGetVersion(int opto, char *version) {
  stubLog.Write("[OptoGetVersion] opto=%d", opto);
  strcpy_s(version, 64, "1.0.0");
}

WHEELIO_API int OptoGetPosition(int opto) {
  stubLog.Write("[OptoGetPosition] opto=%d", opto);
  return 0;
}

WHEELIO_API bool OptoSeenHome(int opto) {
  stubLog.Write("[OptoSeenHome] opto=%d", opto);
  return true;
}

WHEELIO_API int OptoGetErrorState(int opto) {
  stubLog.Write("[OptoGetErrorState] opto=%d", opto);
  // 2 = missing marker flag
  // 3 = missing home flag
  // 1 = no error
  return 1;
}

WHEELIO_API void OptoGetUsbPath(int opto, char *usbPath) {
  stubLog.Write("[OptoGetUsbPath] opto=%d", opto);
  strcpy_s(usbPath, 64, "USB\\VID_1234&PID_5678");
}

WHEELIO_API int SerialPortGetCount() {
  stubLog.Write("[SerialPortGetCount]");
  return 0;
}

WHEELIO_API bool SerialPortPostToSign(int serial, char *msg) {
  stubLog.Write("[SerialPortPostToSign] serial=%d, msg=%s", serial, msg);
  return true;
}
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH)
    DisableThreadLibraryCalls(module);
  return TRUE;
}
