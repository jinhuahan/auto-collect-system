#ifndef __LEVEL_SENSOR_H
#define __LEVEL_SENSOR_H

#include "main.h"

#define LEVEL_SENSOR_COUNT      2

#define LEVEL_HAS_WATER         1
#define LEVEL_NO_WATER          0

void LevelSensor_Init(void);

uint8_t LevelSensor_Read(uint8_t index);
uint8_t LevelSensor_IsWaterDetected(uint8_t index);

uint8_t LevelSensor1_IsWaterDetected(void);
uint8_t LevelSensor2_IsWaterDetected(void);

#endif