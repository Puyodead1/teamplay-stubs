// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#pragma once
#include <Windows.h>

#ifdef TEAMPLAYIO_EXPORTS
#define TEAMPLAYIO_API __declspec(dllexport)
#else
#define TEAMPLAYIO_API __declspec(dllimport)
#endif

typedef unsigned int uint;

extern "C" {
TEAMPLAYIO_API void IO_StartThreads(int isPrimary);
TEAMPLAYIO_API void IO_EndThread();
TEAMPLAYIO_API BOOL IO_IsConnected(uint board);
TEAMPLAYIO_API int IO_GetSerialNumber(uint board);
TEAMPLAYIO_API void IO_GetVersion(uint board, char *version);
TEAMPLAYIO_API void IO_GetHWVersion(uint board, char *version);
TEAMPLAYIO_API void IO_GetDeviceInfo(uint board, char *version);
TEAMPLAYIO_API BOOL IO_IsSecure(unsigned char *source, uint *flags);
TEAMPLAYIO_API void IO_GetIPAddress(const char *iface, char *address);
TEAMPLAYIO_API void IO_LoadIOBoardStates();
TEAMPLAYIO_API void IO_SetDefaultPrice(uint price);
TEAMPLAYIO_API uint IO_GetDefaultPrice();
TEAMPLAYIO_API void IO_SetSpecialPricing(uint plays, uint price);
TEAMPLAYIO_API void IO_ClearSpecialPricing();
TEAMPLAYIO_API uint IO_GetSpecialPricingCount();
TEAMPLAYIO_API void IO_GetSpecialPricing(uint index, uint *plays, uint *price);
TEAMPLAYIO_API uint IO_GetInputState(uint board);
TEAMPLAYIO_API void IO_DefineGroups(uint numGroups);
TEAMPLAYIO_API void IO_DefineCoinMeter(uint index, uint board,
                                       uint centsPerCoin, int meterChannel,
                                       uint meterClicksPerCoin);
TEAMPLAYIO_API void IO_DefineCoinMech(uint index, uint board, uint ioInput,
                                      uint centsPerCount, uint cashAvailable,
                                      int meter);
TEAMPLAYIO_API void IO_ClickCoinMeter(uint board, int meterChannel, int count);
TEAMPLAYIO_API void IO_ClickCoinMeterIndex(int index, int count);
TEAMPLAYIO_API void IO_AddCoinMechToGroup(uint group, uint coinMech);
TEAMPLAYIO_API void IO_DefineTicketMeter(uint meterIndex, uint board,
                                         int output, uint duration, uint delay);
TEAMPLAYIO_API void IO_DefineTicketSpitter(uint index, uint board, int input,
                                           uint output, BOOL invertInputSwitch,
                                           BOOL invertOutput, int meterIndex);
TEAMPLAYIO_API void IO_DefineTicketGroup(uint board, uint group,
                                         uint spitterStart, uint spitterCount);
TEAMPLAYIO_API void IO_ClickTicketMeter(uint board, int meterIndex, int count);
TEAMPLAYIO_API void IO_AddTicketMechToGroup(uint group, uint ticketMech);
TEAMPLAYIO_API uint IO_NewCoinCount(uint board, int index);
TEAMPLAYIO_API BOOL IO_CoinMechSetDisableOutput(uint index, uint ioOutput);
TEAMPLAYIO_API BOOL IO_CoinMechSetDisable(uint index, BOOL disable);
TEAMPLAYIO_API BOOL IO_CoinMechIsDisable(uint index);
TEAMPLAYIO_API uint IO_AvailableCash(uint group);
TEAMPLAYIO_API BOOL IO_UseCash(uint board, uint cashAmount, int index);
TEAMPLAYIO_API uint IO_CashAvailableRange(uint board, uint start, uint count);
TEAMPLAYIO_API BOOL IO_UseCashRange(uint board, uint cashAmount, uint start,
                                    uint count);
TEAMPLAYIO_API uint IO_AvailablePlays(uint group);
TEAMPLAYIO_API BOOL IO_UsePlays(uint group, uint plays);
TEAMPLAYIO_API uint IO_AvailableServiceCredits(uint group);
TEAMPLAYIO_API BOOL IO_UseServiceCredits(uint group, uint serviceCredits);
TEAMPLAYIO_API BOOL IO_AddServiceCredits(uint group, uint serviceCredits);
TEAMPLAYIO_API BOOL IO_CoinSetDisableOutput(uint group, uint board,
                                            uint isOutput);
TEAMPLAYIO_API BOOL IO_CoinSetDisable(uint group, BOOL disable);
TEAMPLAYIO_API BOOL IO_CoinIsDisable(uint group);
TEAMPLAYIO_API BOOL IO_CoinGroupSetDisableThreshold(uint group,
                                                    uint cashAmount);
TEAMPLAYIO_API uint IO_CoinGroupGetDisableThreshold(uint group);
TEAMPLAYIO_API BOOL IO_CoinGroupDebugAddCash(uint group, uint cashAmount);
TEAMPLAYIO_API void IO_AddSpitterDiagTickets(uint board, uint spitter,
                                             uint count);
TEAMPLAYIO_API void IO_ClearAllDiagTickets(uint board);
TEAMPLAYIO_API BOOL IO_AddTickets(uint board, uint group, uint count);
TEAMPLAYIO_API void IO_ClearTickets(uint board, uint group);
TEAMPLAYIO_API uint IO_TicketsRemaining(uint board, uint group);
TEAMPLAYIO_API uint IO_GetSpittersOutOfTickets(uint board, uint group);
TEAMPLAYIO_API void IO_Output(uint board, uint output, BOOL state);
TEAMPLAYIO_API void IO_WriteOutputs(uint board, uint outputs);
TEAMPLAYIO_API uint IO_GetOutputs(uint board);
TEAMPLAYIO_API void IO_SetDefaultOutputs(uint board, uint outputs);
TEAMPLAYIO_API void IO_SetOutputDC(uint board, uint channel, unsigned char dc);
TEAMPLAYIO_API void IO_SetAmp(uint board, BOOL standby, BOOL mute,
                              unsigned char volume);
TEAMPLAYIO_API void IO_PostToSign(const char *msg);
TEAMPLAYIO_API BOOL IO_DefineCommLink(int portNum, int messageSize,
                                      int upstream);
TEAMPLAYIO_API void IO_CloseCommLink(int upStream);
TEAMPLAYIO_API void IO_SendCommMessage(const char *msg, int portNum);
TEAMPLAYIO_API BOOL IO_RecvCommMessage(unsigned char *msg, int *portNum);
TEAMPLAYIO_API void IO_EnableCommMessageQueue(BOOL enable);
TEAMPLAYIO_API void IO_EndCommThreads();
TEAMPLAYIO_API void IO_InitGameLog(int isPrimary);
TEAMPLAYIO_API void IO_Log(const char *text);
TEAMPLAYIO_API void IO_CloseGameLog();
TEAMPLAYIO_API void IO_GetTimeString(unsigned char *timeStr);
TEAMPLAYIO_API uint IO_CashAvailable(uint board, int idx);
TEAMPLAYIO_API int IO_SpinnerGetCurrentValue(uint spinner);
TEAMPLAYIO_API int IO_SpinnerGetAverageValue(uint spinner);
TEAMPLAYIO_API void IO_SpinnerUpdateDelay(uint updateDelay);
TEAMPLAYIO_API void IO_SetTicketDispenserChannels(uint dispenser, int input,
                                                  uint output,
                                                  bool invertInputSwitch,
                                                  int echoIndex);
TEAMPLAYIO_API bool IO_AddToTickets(uint count, uint dispenser);
TEAMPLAYIO_API uint IO_TicketsToDispense();
TEAMPLAYIO_API void IO_SetTicketEchoChannels();
TEAMPLAYIO_API void IO_ClickTicketEcho(int idx, int count);
TEAMPLAYIO_API bool IO_DefineSerialSign(int portNum, int signType);
} // extern "C"
