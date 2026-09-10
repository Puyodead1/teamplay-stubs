// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#include "camio.h"
#include <opencv2/opencv.hpp>

static cv::VideoCapture *cap = nullptr;
static int camCount = -1; // cache

extern "C" {

CAMIO_API int CamInit(int hwCam, int mode) {
  try {
    if (cap != nullptr) {
      cap->release();
      delete cap;
      cap = nullptr;
    }
    cap = new cv::VideoCapture();
    cap->open(hwCam, cv::CAP_ANY);
    return cap->isOpened() ? 1 : 0;
  } catch (...) {
    return 0;
  }
}

CAMIO_API int CamShutdown() {
  if (cap) {
    cap->release();
    delete cap;
    cap = nullptr;
  }
  return 1;
}

CAMIO_API int CamStart(int cam) { return cap && cap->isOpened() ? 1 : 0; }

CAMIO_API int CamStop(int cam) { return 1; }

CAMIO_API int CamChangeDimensions(int cam, int width, int height) {
  if (!cap)
    return 0;
  cap->set(cv::CAP_PROP_FRAME_WIDTH, width);
  cap->set(cv::CAP_PROP_FRAME_HEIGHT, height);
  return 1;
}

CAMIO_API int CamGetFrame(int cam, unsigned char **data, int dataWidth,
                          int dataHeight, int *frameWidth, int *frameHeight) {
  if (!cap || !cap->isOpened())
    return 0;
  cv::Mat frame;
  if (!cap->read(frame))
    return 0;
  cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
  *frameWidth = frame.cols;
  *frameHeight = frame.rows;
  memcpy(*data, frame.data, frame.cols * frame.rows * 3);
  return 1;
}

CAMIO_API int CamGetFrame2(int cam, unsigned char **data, int *frameWidth,
                           int *frameHeight) {
  if (!cap || !cap->isOpened())
    return 0;
  cv::Mat frame;
  if (!cap->read(frame))
    return 0;
  cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
  *frameWidth = frame.cols;
  *frameHeight = frame.rows;
  memcpy(*data, frame.data, frame.cols * frame.rows * 3);
  return 1;
}

CAMIO_API void CamGetMaxDimensions(int cam, int *width, int *height) {
  if (cap) {
    *width = (int)cap->get(cv::CAP_PROP_FRAME_WIDTH);
    *height = (int)cap->get(cv::CAP_PROP_FRAME_HEIGHT);
  }
}

CAMIO_API int CamGetCamCount() {
  // if (camCount >= 0) return camCount;
  // camCount = 0;
  // for (int i = 0; i < 4; i++)
  //{
  //     cv::VideoCapture test;
  //     if (test.open(i, cv::CAP_DSHOW)) { camCount++; test.release(); }
  //     else break;
  // }
  // return camCount;
  return 1;
}

CAMIO_API int CamGetCamStatus(int cam) {
  return (cap && cap->isOpened()) ? 1 : 0;
}

CAMIO_API int CamGetBrightness(int cam, int *value, int *defaultValue, int *min,
                               int *max, int *step) {
  *value = cap ? (int)cap->get(cv::CAP_PROP_BRIGHTNESS) : 128;
  *defaultValue = 128;
  *min = 0;
  *max = 255;
  *step = 1;
  return 1;
}

CAMIO_API int CamGetContrast(int cam, int *value, int *defaultValue, int *min,
                             int *max, int *step) {
  *value = cap ? (int)cap->get(cv::CAP_PROP_CONTRAST) : 128;
  *defaultValue = 128;
  *min = 0;
  *max = 255;
  *step = 1;
  return 1;
}

CAMIO_API int CamGetSaturation(int cam, int *value, int *defaultValue, int *min,
                               int *max, int *step) {
  *value = cap ? (int)cap->get(cv::CAP_PROP_SATURATION) : 128;
  *defaultValue = 128;
  *min = 0;
  *max = 255;
  *step = 1;
  return 1;
}

CAMIO_API int CamGetHue(int cam, int *value, int *defaultValue, int *min,
                        int *max, int *step) {
  *value = cap ? (int)cap->get(cv::CAP_PROP_HUE) : 0;
  *defaultValue = 0;
  *min = -180;
  *max = 180;
  *step = 1;
  return 1;
}

CAMIO_API int CamGetWhiteBalanceTemp(int cam, int *value, int *defaultValue,
                                     int *min, int *max, int *step) {
  *value = cap ? (int)cap->get(cv::CAP_PROP_WB_TEMPERATURE) : 4000;
  *defaultValue = 4000;
  *min = 2800;
  *max = 6500;
  *step = 10;
  return 1;
}

CAMIO_API int CamGetExposureAbsolute(int cam, int *value, int *defaultValue,
                                     int *min, int *max, int *step) {
  *value = cap ? (int)cap->get(cv::CAP_PROP_EXPOSURE) : 166;
  *defaultValue = 166;
  *min = 1;
  *max = 5000;
  *step = 1;
  return 1;
}

CAMIO_API int CamGetExposureAuto(int cam, int *value, int *defaultValue,
                                 int *min, int *max, int *step) {
  *value = cap ? (int)cap->get(cv::CAP_PROP_AUTO_EXPOSURE) : 3;
  *defaultValue = 3;
  *min = 0;
  *max = 3;
  *step = 1;
  return 1;
}

CAMIO_API int CamSetBrightness(int cam, int value) {
  return cap ? (cap->set(cv::CAP_PROP_BRIGHTNESS, value) ? 1 : 0) : 0;
}

CAMIO_API int CamSetContrast(int cam, int value) {
  return cap ? (cap->set(cv::CAP_PROP_CONTRAST, value) ? 1 : 0) : 0;
}

CAMIO_API int CamSetSaturation(int cam, int value) {
  return cap ? (cap->set(cv::CAP_PROP_SATURATION, value) ? 1 : 0) : 0;
}

CAMIO_API int CamSetHue(int cam, int value) {
  return cap ? (cap->set(cv::CAP_PROP_HUE, value) ? 1 : 0) : 0;
}

CAMIO_API int CamSetWhiteBalanceTemp(int cam, int value) {
  return cap ? (cap->set(cv::CAP_PROP_WB_TEMPERATURE, value) ? 1 : 0) : 0;
}

CAMIO_API int CamSetExposureAbsolute(int cam, int value) {
  return cap ? (cap->set(cv::CAP_PROP_EXPOSURE, value) ? 1 : 0) : 0;
}

CAMIO_API int CamSetExposureAuto(int cam, int value) {
  return cap ? (cap->set(cv::CAP_PROP_AUTO_EXPOSURE, value) ? 1 : 0) : 0;
}

CAMIO_API void CamScale(unsigned char *src, int srcWidth, int srcHeight,
                        unsigned char *dst, int dstWidth, int dstHeight) {
  cv::Mat srcMat(srcHeight, srcWidth, CV_8UC3, src);
  cv::Mat dstMat(dstHeight, dstWidth, CV_8UC3, dst);
  cv::resize(srcMat, dstMat, cv::Size(dstWidth, dstHeight), 0, 0,
             cv::INTER_LINEAR);
}

CAMIO_API void CamScaleColor32(Color32 *src, int srcWidth, int srcHeight,
                               unsigned char *dst, int dstWidth,
                               int dstHeight) {
  cv::Mat srcMat(srcHeight, srcWidth, CV_8UC4, src);
  cv::Mat dstMat(dstHeight, dstWidth, CV_8UC3, dst);
  cv::Mat tmp;
  cv::resize(srcMat, tmp, cv::Size(dstWidth, dstHeight), 0, 0,
             cv::INTER_LINEAR);
  cv::cvtColor(tmp, dstMat, cv::COLOR_RGBA2RGB);
}

CAMIO_API void CamScaleAlpha(unsigned char *src, int srcWidth, int srcHeight,
                             unsigned char *dst, int dstWidth, int dstHeight) {
  cv::Mat srcMat(srcHeight, srcWidth, CV_8UC4, src);
  cv::Mat dstMat(dstHeight, dstWidth, CV_8UC4, dst);
  cv::resize(srcMat, dstMat, cv::Size(dstWidth, dstHeight), 0, 0,
             cv::INTER_LINEAR);
}

CAMIO_API void CamScaleAlphaColor32(Color32 *src, int srcWidth, int srcHeight,
                                    unsigned char *dst, int dstWidth,
                                    int dstHeight) {
  cv::Mat srcMat(srcHeight, srcWidth, CV_8UC4, src);
  cv::Mat dstMat(dstHeight, dstWidth, CV_8UC4, dst);
  cv::resize(srcMat, dstMat, cv::Size(dstWidth, dstHeight), 0, 0,
             cv::INTER_LINEAR);
}

CAMIO_API void CamScalePartial(unsigned char *src, int srcWidth, int srcHeight,
                               int srcWidthOffset, int srcHeightOffset,
                               unsigned char *dst, int dstWidth,
                               int dstHeight) {
  cv::Mat srcFull(srcHeight, srcWidth, CV_8UC3, src);
  int cropW = srcWidth - srcWidthOffset;
  int cropH = srcHeight - srcHeightOffset;
  cv::Mat srcCrop =
      srcFull(cv::Rect(srcWidthOffset, srcHeightOffset, cropW, cropH));
  cv::Mat dstMat(dstHeight, dstWidth, CV_8UC3, dst);
  cv::resize(srcCrop, dstMat, cv::Size(dstWidth, dstHeight), 0, 0,
             cv::INTER_LINEAR);
}

CAMIO_API int CamLoadPng(const char *filename, unsigned char *buffer,
                         int *width, int *height, int force24bit) {
  *width = 0;
  *height = 0;
  return 1;
}

CAMIO_API int CamScaleLoadPng(const char *filename, unsigned char *buffer,
                              int scaleWidth, int scaleHeight, int force24bit) {
  return 1;
}

CAMIO_API int CamLoadBorder(const char *filename, unsigned char *buffer,
                            int scaleWidth, int scaleHeight) {
  return 1;
}

CAMIO_API int CamWritePng(const char *filename, unsigned char *buffer,
                          int width, int height) {
  return 1;
}

CAMIO_API int CamReadPngInfo(const char *filename, int *width, int *height,
                             int *numBits) {
  *width = 0;
  *height = 0;
  *numBits = 24;
  return 1;
}

CAMIO_API int CamStartIntrusionCapture(int cam, int numFrames,
                                       int frameInterval, const char *path) {
  return 1;
}

CAMIO_API int CamDXTCompress(const char *srcFilename, const char *dstFilename,
                             int scaleWidth, int scaleHeight, int dxtType,
                             int isBorder) {
  return 1;
}

CAMIO_API int CamWriteJpg(const char *filename, unsigned char *data, int width,
                          int height, int quality) {
  return 1;
}

CAMIO_API void CamResetUsb() {}

} // extern "C"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call,
                      LPVOID lpReserved) {
  return TRUE;
}