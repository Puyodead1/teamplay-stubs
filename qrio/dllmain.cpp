#include "qrio.h"

extern "C" {

    QRIO_API int QrInit()
    {
        return 1;
    }

    QRIO_API int QrShutdown()
    {
        return 1;
    }

    QRIO_API int QrGetQrForUrl(const char* url, unsigned char* buffer)
    {
        return 1;
    }

} // extern "C"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    return TRUE;
}