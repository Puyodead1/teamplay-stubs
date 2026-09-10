// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#define NOMINMAX
#include "../StubLog.h"
#include "pololuio.h"

static StubLog stubLog("pololuio.log");
static bool initialized = false;

#define POLOLUIO_API __declspec(dllexport)

extern "C" {

POLOLUIO_API int Motor_Init(float speedIncrement, int timeInterval, int version,
                            char **filepath) {
  if (!filepath) {
    stubLog.Write("[Motor_Init] speedIncrement=%f timeInterval=%d version=%d; "
                  "Missing filepath - Init failed",
                  speedIncrement, timeInterval, version);
    return -1;
  }
  initialized = true;
  stubLog.Write("[Motor_Init] speedIncrement=%f timeInterval=%d version=%d",
                speedIncrement, timeInterval, version);
  // write some dummy file path
  *filepath = _strdup("C:\\Pololu\\MotorController\\config.txt");
  return 0;
}

POLOLUIO_API int Motor_Shutdown() {
  initialized = false;
  stubLog.Write("[Motor_Shutdown]");
  stubLog.Close();
  return 1;
}

POLOLUIO_API int Motor_GetBoardCount() { return 1; }

POLOLUIO_API extern void Motor_SetSpeedTiming(uint board, float speedIncrement,
                                              int timeInterval) {
  stubLog.Write("[Motor_SetSpeedTiming] board=%d, speedIncrement=%f, "
                "timeInterval=%d; Not initialized",
                board, speedIncrement, timeInterval);
}

POLOLUIO_API void Motor_Forward(uint board, float speed) {
  stubLog.Write("[Motor_Forward] board=%d, speed=%f", board, speed);
}

POLOLUIO_API void Motor_Reverse(uint board, float speed) {
  stubLog.Write("[Motor_Reverse] board=%d, speed=%f", board, speed);
}

POLOLUIO_API void Motor_Brake(uint board, float speed) {
  stubLog.Write("[Motor_Brake] board=%d, speed=%f", board, speed);
}

POLOLUIO_API int Motor_Version(uint board) {
  stubLog.Write("[Motor_Version] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetTargetSpeed(uint board) {
  stubLog.Write("[Motor_GetTargetSpeed] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetSpeed(uint board) {
  stubLog.Write("[Motor_GetSpeed] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetBrakeAmount(uint board) {
  stubLog.Write("[Motor_GetBrakeAmount] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetVinMv(uint board) {
  stubLog.Write("[Motor_GetVinMv] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetTempA(uint board) {
  stubLog.Write("[Motor_GetTempA] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GeTempB(uint board) {
  stubLog.Write("[Motor_GeTempB] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetRawCurrent(uint board) {
  stubLog.Write("[Motor_GetRawCurrent] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetCurrent(uint board) {
  stubLog.Write("[Motor_GetCurrent] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetErrorStatus(uint board) {
  stubLog.Write("[Motor_GetErrorStatus] board=%d", board);
  // & 32768 is the bit for max current error
  return 0;
}

POLOLUIO_API int Motor_SetMaxCurrentLimit(uint board, int maxLimit,
                                          int delayTime) {
  stubLog.Write(
      "[Motor_SetMaxCurrentLimit] board=%d, maxLimit=%d, delayTime=%d", board,
      maxLimit, delayTime);
  return 1;
}

POLOLUIO_API int Motor_ClearMaxCurrentError(uint board) {
  stubLog.Write("[Motor_ClearMaxCurrentError] board=%d", board);
  return 1;
}

POLOLUIO_API int Motor_GetCurrentLimitTriggerValue(uint board) {
  stubLog.Write("[Motor_GetCurrentLimitTriggerValue] board=%d", board);
  return 1;
}

POLOLUIO_API int Stepper_GetCount() {
  stubLog.Write("[Stepper_GetCount]");
  return 1;
}

POLOLUIO_API void Stepper_SetTargetPosition(uint stepper, int position) {
  stubLog.Write("[Stepper_SetTargetPosition] stepper=%d, position=%d", stepper,
                position);
}

POLOLUIO_API void Stepper_SetTargetVelocity(uint stepper, int velocity) {
  stubLog.Write("[Stepper_SetTargetVelocity] stepper=%d, velocity=%d", stepper,
                velocity);
}

POLOLUIO_API void Stepper_HaltAndSetPosition(uint stepper, int position) {
  stubLog.Write("[Stepper_HaltAndSetPosition] stepper=%d, position=%d", stepper,
                position);
}

POLOLUIO_API void Stepper_HaltAndHold(uint stepper) {
  stubLog.Write("[Stepper_HaltAndHold] stepper=%d", stepper);
}

POLOLUIO_API void Stepper_GoHome(uint stepper, bool forward) {
  stubLog.Write("[Stepper_GoHome] stepper=%d forward=%d", stepper, forward);
}

POLOLUIO_API void Stepper_ResetCommandTimeout(uint stepper) {
  stubLog.Write("[Stepper_ResetCommandTimeout] stepper=%d", stepper);
}

POLOLUIO_API void Stepper_Deenergize(uint stepper) {
  stubLog.Write("[Stepper_Deenergize] stepper=%d", stepper);
}

POLOLUIO_API void Stepper_Energize(uint stepper) {
  stubLog.Write("[Stepper_Energize] stepper=%d", stepper);
}

POLOLUIO_API void Stepper_ExitSafeStart(uint stepper) {
  stubLog.Write("[Stepper_ExitSafeStart] stepper=%d", stepper);
}

POLOLUIO_API void Stepper_EnterSafeStart(uint stepper) {
  stubLog.Write("[Stepper_EnterSafeStart] stepper=%d", stepper);
}

POLOLUIO_API void Stepper_Reset(uint stepper) {
  stubLog.Write("[Stepper_Reset] stepper=%d", stepper);
}

POLOLUIO_API void Stepper_ClearDriverError(uint stepper) {
  stubLog.Write("[Stepper_ClearDriverError] stepper=%d", stepper);
}

POLOLUIO_API void Stepper_SetMaxSpeed(uint stepper, uint max_speed) {
  stubLog.Write("[Stepper_SetMaxSpeed] stepper=%d, max_speed=%d", stepper,
                max_speed);
}

POLOLUIO_API void Stepper_SetStartingSpeed(uint stepper, uint starting_speed) {
  stubLog.Write("[Stepper_SetStartingSpeed] stepper=%d, starting_speed=%d",
                stepper, starting_speed);
}

POLOLUIO_API void Stepper_SetMaxAccel(uint stepper, uint max_accel) {
  stubLog.Write("[Stepper_SetMaxAccel] stepper=%d, max_accel=%d", stepper,
                max_accel);
}

POLOLUIO_API void Stepper_SetMaxDecel(uint stepper, uint max_decel) {
  stubLog.Write("[Stepper_SetMaxDecel] stepper=%d, max_decel=%d", stepper,
                max_decel);
}

POLOLUIO_API void Stepper_SetStepMode(uint stepper, uint step) {
  stubLog.Write("[Stepper_SetStepMode] stepper=%d, step=%d", stepper, step);
}

POLOLUIO_API void Stepper_SetCurrentLimit(uint stepper, uint current_limit) {
  stubLog.Write("[Stepper_SetCurrentLimit] stepper=%d, current_limit=%d",
                stepper, current_limit);
}

POLOLUIO_API uint Stepper_GetOperationState(uint stepper) {
  stubLog.Write("[Stepper_GetOperationState] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API int Stepper_GetIsEnergized(uint stepper) {
  stubLog.Write("[Stepper_GetIsEnergized] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API uint Stepper_GetErrorStatus(uint stepper) {
  stubLog.Write("[Stepper_GetErrorStatus] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API int Stepper_GetTargetPosition(uint stepper) {
  stubLog.Write("[Stepper_GetTargetPosition] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API int Stepper_GetTargetVelocity(uint stepper) {
  stubLog.Write("[Stepper_GetTargetVelocity] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API uint Stepper_GetStartingSpeed(uint stepper) {
  stubLog.Write("[Stepper_GetStartingSpeed] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API uint Stepper_GetMaxSpeed(uint stepper) {
  stubLog.Write("[Stepper_GetMaxSpeed] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API uint Stepper_GetMaxDecel(uint stepper) {
  stubLog.Write("[Stepper_GetMaxDecel] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API uint Stepper_GetMaxAccel(uint stepper) {
  stubLog.Write("[Stepper_GetMaxAccel] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API int Stepper_GetCurrentPosition(uint stepper) {
  stubLog.Write("[Stepper_GetCurrentPosition] stepper=%d", stepper);
  return 0;
}

POLOLUIO_API int Stepper_GetCurrentVelocity(uint stepper) {
  stubLog.Write("[Stepper_GetCurrentVelocity] stepper=%d", stepper);
  return 0;
}
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH)
    DisableThreadLibraryCalls(module);
  return TRUE;
}
