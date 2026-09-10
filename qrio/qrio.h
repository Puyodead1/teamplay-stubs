#pragma once
#include <windows.h>

#define QRIO_API __declspec(dllexport)

extern "C" {

	QRIO_API int QrInit();
	QRIO_API int QrShutdown();
	QRIO_API int QrGetQrForUrl(const char* url, unsigned char* buffer);

} // extern "C"