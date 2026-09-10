// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#include "printerio.h"
#include <string.h>

extern "C" {

PRINTERIO_API int PrinterInit(int isPrimary, int marginCut,
                              const char *iccRgbPath, const char *iccRx1Path,
                              const char *icc620Path) {
  return 1;
}

PRINTERIO_API int PrinterSetFlags(uint flags) { return 1; }

PRINTERIO_API uint PrinterPrint(unsigned char *image, int width, int height,
                                int numCopies, BOOL cut) {
  return 1;
}

PRINTERIO_API int PrinterShutdown() { return 1; }

PRINTERIO_API int PrinterGetPrinterCount() { return 1; }

PRINTERIO_API int PrinterGetPrinterType(uint printer, char *type) {
  strcpy_s(type, 13, "STUB_PRINTER");
  return 1;
}

PRINTERIO_API int PrinterGetSerialNumber(uint printer, char *serial) {
  strcpy_s(serial, 9, "00000000");
  return 1;
}

PRINTERIO_API int PrinterGetPrintsRemaining(uint printer) { return 9999; }

PRINTERIO_API int PrinterGetPrinterResolution(uint printer, int *width,
                                              int *height, int *is4x6) {
  *width = 1800;
  *height = 1200;
  *is4x6 = 1;
  return 1;
}

PRINTERIO_API int PrinterGetPrintStatus(uint id, int *printCount) {
  *printCount = 0;
  return 1;
}

PRINTERIO_API int PrinterGetStatusText(uint printer, char *text) {
  strcpy_s(text, 3, "OK");
  return 1;
}

PRINTERIO_API int PrinterGetHeadCount(uint printer) { return 1; }

PRINTERIO_API int PrinterGetHeadStatus(uint printer, uint head) {
  return 0; // 1=error
}

PRINTERIO_API int PrinterGetHeadStatusText(uint printer, uint head,
                                           char *text) {
  strcpy_s(text, 3, "OK");
  return 1;
}

PRINTERIO_API int PrinterGetHeadPrintsRemaining(uint printer, uint head) {
  return 9999;
}

PRINTERIO_API int PrinterGetHeadMediaInfo(uint printer, uint head, char *text) {
  strcpy_s(text, 11, "STUB_MEDIA");
  return 1;
}

PRINTERIO_API int PrinterGetHeadWidth(uint printer, uint head) { return 1800; }

PRINTERIO_API int PrinterGetHeadHeight(uint printer, uint head) { return 1200; }

PRINTERIO_API int PrinterHeadPrint(uint printer, uint head,
                                   unsigned char *image, int width, int height,
                                   BOOL cut) {
  return 1;
}

} // extern "C"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call,
                      LPVOID lpReserved) {
  return TRUE;
}