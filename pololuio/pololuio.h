// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#pragma once
#include <Windows.h>
#include <cstdint>

#ifdef POLOLUIO_EXPORTS
#define POLOLUIO_API __declspec(dllexport)
#else
#define POLOLUIO_API __declspec(dllimport)
#endif

typedef unsigned int uint;

extern "C" {
POLOLUIO_API int Motor_Shutdown();
POLOLUIO_API int Motor_GetBoardCount();
POLOLUIO_API extern void Motor_SetSpeedTiming(uint board, float speedIncrement,
                                              int timeInterval);
POLOLUIO_API void Motor_Forward(uint board, float speed);
POLOLUIO_API void Motor_Reverse(uint board, float speed);
POLOLUIO_API void Motor_Brake(uint board, float speed);
POLOLUIO_API int Motor_Version(uint board);
POLOLUIO_API int Motor_GetTargetSpeed(uint board);
POLOLUIO_API int Motor_GetSpeed(uint board);
POLOLUIO_API int Motor_GetBrakeAmount(uint board);
POLOLUIO_API int Motor_GetVinMv(uint board);
POLOLUIO_API int Motor_GetTempA(uint board);
POLOLUIO_API int Motor_GeTempB(uint board);
POLOLUIO_API int Motor_GetRawCurrent(uint board);
POLOLUIO_API int Motor_GetCurrent(uint board);
POLOLUIO_API int Motor_GetErrorStatus(uint board);
POLOLUIO_API int Motor_SetMaxCurrentLimit(uint board, int maxLimit,
                                          int delayTime);
POLOLUIO_API int Motor_ClearMaxCurrentError(uint board);
POLOLUIO_API int Motor_GetCurrentLimitTriggerValue(uint board);
POLOLUIO_API int Stepper_GetCount();
POLOLUIO_API void Stepper_SetTargetPosition(uint stepper, int position);
POLOLUIO_API void Stepper_SetTargetVelocity(uint stepper, int velocity);
POLOLUIO_API void Stepper_HaltAndSetPosition(uint stepper, int position);
POLOLUIO_API void Stepper_HaltAndHold(uint stepper);
POLOLUIO_API void Stepper_GoHome(uint stepper, bool forward);
POLOLUIO_API void Stepper_ResetCommandTimeout(uint stepper);
POLOLUIO_API void Stepper_Deenergize(uint stepper);
POLOLUIO_API void Stepper_Energize(uint stepper);
POLOLUIO_API void Stepper_ExitSafeStart(uint stepper);
POLOLUIO_API void Stepper_EnterSafeStart(uint stepper);
POLOLUIO_API void Stepper_Reset(uint stepper);
POLOLUIO_API void Stepper_ClearDriverError(uint stepper);
POLOLUIO_API void Stepper_SetMaxSpeed(uint stepper, uint max_speed);
POLOLUIO_API void Stepper_SetStartingSpeed(uint stepper, uint starting_speed);
POLOLUIO_API void Stepper_SetMaxAccel(uint stepper, uint max_accel);
POLOLUIO_API void Stepper_SetMaxDecel(uint stepper, uint max_decel);
POLOLUIO_API void Stepper_SetStepMode(uint stepper, uint step);
POLOLUIO_API void Stepper_SetCurrentLimit(uint stepper, uint current_limit);
POLOLUIO_API uint Stepper_GetOperationState(uint stepper);
POLOLUIO_API int Stepper_GetIsEnergized(uint stepper);
POLOLUIO_API uint Stepper_GetErrorStatus(uint stepper);
POLOLUIO_API int Stepper_GetTargetPosition(uint stepper);
POLOLUIO_API int Stepper_GetTargetVelocity(uint stepper);
POLOLUIO_API uint Stepper_GetStartingSpeed(uint stepper);
POLOLUIO_API uint Stepper_GetMaxSpeed(uint stepper);
POLOLUIO_API uint Stepper_GetMaxDecel(uint stepper);
POLOLUIO_API uint Stepper_GetMaxAccel(uint stepper);
POLOLUIO_API int Stepper_GetCurrentPosition(uint stepper);
POLOLUIO_API int Stepper_GetCurrentVelocity(uint stepper);
} // extern "C"
