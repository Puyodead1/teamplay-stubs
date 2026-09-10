#pragma once
#include <windows.h>

#define PRINTERIO_API __declspec(dllexport)
typedef unsigned int uint;

extern "C" {

	PRINTERIO_API int PrinterInit(int isPrimary, int marginCut, const char* iccRgbPath, const char* iccRx1Path, const char* icc620Path);
	PRINTERIO_API int PrinterSetFlags(uint flags);
	PRINTERIO_API uint PrinterPrint(unsigned char* image, int width, int height, int numCopies, BOOL cut);
	PRINTERIO_API int PrinterShutdown();
	PRINTERIO_API int PrinterGetPrinterCount();
	PRINTERIO_API int PrinterGetPrinterType(uint printer, char* type);
	PRINTERIO_API int PrinterGetSerialNumber(uint printer, char* serial);
	PRINTERIO_API int PrinterGetPrintsRemaining(uint printer);
	PRINTERIO_API int PrinterGetPrinterResolution(uint printer, int* width, int* height, int* is4x6);
	PRINTERIO_API int PrinterGetPrintStatus(uint id, int* printCount);
	PRINTERIO_API int PrinterGetStatusText(uint printer, char* text);
	PRINTERIO_API int PrinterGetHeadCount(uint printer);
	PRINTERIO_API int PrinterGetHeadStatus(uint printer, uint head);
	PRINTERIO_API int PrinterGetHeadStatusText(uint printer, uint head, char* text);
	PRINTERIO_API int PrinterGetHeadPrintsRemaining(uint printer, uint head);
	PRINTERIO_API int PrinterGetHeadMediaInfo(uint printer, uint head, char* text);
	PRINTERIO_API int PrinterGetHeadWidth(uint printer, uint head);
	PRINTERIO_API int PrinterGetHeadHeight(uint printer, uint head);
	PRINTERIO_API int PrinterHeadPrint(uint printer, uint head, unsigned char* image, int width, int height, BOOL cut);

} // extern "C"