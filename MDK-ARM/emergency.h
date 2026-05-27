#ifndef __EMERGENCY_H
#define __EMERGENCY_H

#include "main.h"

#define EMERGENCY_NOT_TRIGGERED     0
#define EMERGENCY_TRIGGERED         1

#define PRESSURE_LIMIT_DEFAULT      1.0f

void Emergency_Init(void);

void Emergency_Check(void);
void Emergency_Trigger(void);
void Emergency_Handle(void);
void Emergency_Clear(void);

uint8_t Emergency_IsTriggered(void);

void Emergency_SetPressureThreshold(float threshold);
float Emergency_GetLastPressure(void);

#endif
