#pragma once
#include <windows.h>

#define CAMIO_API __declspec(dllexport)

struct Color32
{
    unsigned char r, g, b, a;
};

extern "C" {

    CAMIO_API int CamInit(int hwCam, int mode);
    CAMIO_API int CamShutdown();
    CAMIO_API int CamStart(int cam);
    CAMIO_API int CamStop(int cam);
    CAMIO_API int CamChangeDimensions(int cam, int width, int height);
    CAMIO_API int CamGetFrame(int cam, unsigned char** data, int dataWidth, int dataHeight, int* frameWidth, int* frameHeight);
    CAMIO_API int CamGetFrame2(int cam, unsigned char** data, int* frameWidth, int* frameHeight);
    CAMIO_API void CamGetMaxDimensions(int cam, int* width, int* height);
    CAMIO_API int CamGetCamCount();
    CAMIO_API int CamGetCamStatus(int cam);
    CAMIO_API int CamGetBrightness(int cam, int* value, int* defaultValue, int* min, int* max, int* step);
    CAMIO_API int CamGetContrast(int cam, int* value, int* defaultValue, int* min, int* max, int* step);
    CAMIO_API int CamGetSaturation(int cam, int* value, int* defaultValue, int* min, int* max, int* step);
    CAMIO_API int CamGetHue(int cam, int* value, int* defaultValue, int* min, int* max, int* step);
    CAMIO_API int CamGetWhiteBalanceTemp(int cam, int* value, int* defaultValue, int* min, int* max, int* step);
    CAMIO_API int CamGetExposureAbsolute(int cam, int* value, int* defaultValue, int* min, int* max, int* step);
    CAMIO_API int CamGetExposureAuto(int cam, int* value, int* defaultValue, int* min, int* max, int* step);
    CAMIO_API int CamSetBrightness(int cam, int value);
    CAMIO_API int CamSetContrast(int cam, int value);
    CAMIO_API int CamSetSaturation(int cam, int value);
    CAMIO_API int CamSetHue(int cam, int value);
    CAMIO_API int CamSetWhiteBalanceTemp(int cam, int value);
    CAMIO_API int CamSetExposureAbsolute(int cam, int value);
    CAMIO_API int CamSetExposureAuto(int cam, int value);
    CAMIO_API void CamScale(unsigned char* src, int srcWidth, int srcHeight, unsigned char* dst, int dstWidth, int dstHeight);
    CAMIO_API void CamScaleColor32(Color32* src, int srcWidth, int srcHeight, unsigned char* dst, int dstWidth, int dstHeight);
    CAMIO_API void CamScaleAlpha(unsigned char* src, int srcWidth, int srcHeight, unsigned char* dst, int dstWidth, int dstHeight);
    CAMIO_API void CamScaleAlphaColor32(Color32* src, int srcWidth, int srcHeight, unsigned char* dst, int dstWidth, int dstHeight);
    CAMIO_API void CamScalePartial(unsigned char* src, int srcWidth, int srcHeight, int srcWidthOffset, int srcHeightOffset, unsigned char* dst, int dstWidth, int dstHeight);
    CAMIO_API int CamLoadPng(const char* filename, unsigned char* buffer, int* width, int* height, int force24bit);
    CAMIO_API int CamScaleLoadPng(const char* filename, unsigned char* buffer, int scaleWidth, int scaleHeight, int force24bit);
    CAMIO_API int CamLoadBorder(const char* filename, unsigned char* buffer, int scaleWidth, int scaleHeight);
    CAMIO_API int CamWritePng(const char* filename, unsigned char* buffer, int width, int height);
    CAMIO_API int CamReadPngInfo(const char* filename, int* width, int* height, int* numBits);
    CAMIO_API int CamStartIntrusionCapture(int cam, int numFrames, int frameInterval, const char* path);
    CAMIO_API int CamDXTCompress(const char* srcFilename, const char* dstFilename, int scaleWidth, int scaleHeight, int dxtType, int isBorder);
    CAMIO_API int CamWriteJpg(const char* filename, unsigned char* data, int width, int height, int quality);
    CAMIO_API void CamResetUsb();

} // extern "C"