#ifndef __PRESSURE_SENSOR_H
#define __PRESSURE_SENSOR_H

#include "main.h"

#define PRESSURE_SENSOR_ADDR        0x01
#define PRESSURE_FUNCTION_CODE      0x03
#define PRESSURE_REGISTER_ADDR      0x0000
#define PRESSURE_SCALE              100.0f
#define PRESSURE_READ_OK            1
#define PRESSURE_READ_ERROR         0

void PressureSensor_Init(void);
uint8_t PressureSensor_Read(float *pressure_mpa);

#endif
