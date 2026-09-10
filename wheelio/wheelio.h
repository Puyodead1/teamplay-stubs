#pragma once
#include <Windows.h>

#ifdef WHEELIO_EXPORTS
#define WHEELIO_API __declspec(dllexport)
#else
#define WHEELIO_API __declspec(dllimport)
#endif

typedef unsigned int uint;
typedef unsigned long long ulong;

extern "C" {
WHEELIO_API int WheelInit(int timeout);
WHEELIO_API int WheelShutdown();
WHEELIO_API int WheelGetCount();
WHEELIO_API void WheelUseRaw(int wheel);
WHEELIO_API void WheelUseAngle(int wheel);
WHEELIO_API void WheelUseDelta(int wheel, int delta);
WHEELIO_API void WheelGetVersion(int wheel, char *version);
WHEELIO_API int WheelGetAngle(int wheel);
WHEELIO_API float WheelGetAngleSignal(int wheel, int *signal);
WHEELIO_API int SignGetCount();
WHEELIO_API void SignGetVersion(int sign, char *version);
WHEELIO_API int SignNum(int sign, int num);
WHEELIO_API int SignNumz(int sign, int num);
WHEELIO_API int SignText(int sign, char *text);
WHEELIO_API int BigSignGetCount();
WHEELIO_API void BigSignGetVersion(int sign, char *version);
WHEELIO_API int BigSignNum(int sign, int num);
WHEELIO_API int BigSignNumz(int sign, int num);
WHEELIO_API int BigSignText(int sign, char *text);
WHEELIO_API int OptoGetCount();
WHEELIO_API void OptoGetVersion(int opto, char *version);
WHEELIO_API int OptoGetPosition(int opto);
WHEELIO_API bool OptoSeenHome(int opto);
WHEELIO_API int OptoGetErrorState(int opto);
WHEELIO_API void OptoGetUsbPath(int opto, char *usbPath);
WHEELIO_API int SerialPortGetCount();
WHEELIO_API bool SerialPortPostToSign(int serial, char *msg);
} // extern "C"
