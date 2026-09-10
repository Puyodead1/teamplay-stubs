#pragma once
#include <Windows.h>

#ifdef TOUCHIO_EXPORTS
#define TOUCHIO_API __declspec(dllexport)
#else
#define TOUCHIO_API __declspec(dllimport)
#endif

typedef unsigned int uint;
typedef unsigned long long ulong;

extern "C" {
TOUCHIO_API int TouchInit(int mode, int hw);
TOUCHIO_API int TouchShutdown();
TOUCHIO_API int TouchGetCount();
TOUCHIO_API int TouchGetPosition(uint index, int *x, int *y);
TOUCHIO_API ulong TouchGetUsbPath(uint index);
} // extern "C"
