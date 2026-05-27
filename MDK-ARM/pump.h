#ifndef __PUMP_H
#define __PUMP_H

#include "main.h"

#define PUMP1_ADDR                  0x02
#define PUMP2_ADDR                  0x03

#define PUMP_OK                     1
#define PUMP_ERROR                  0

#define PUMP_COIL_START_STOP        0x0000
#define PUMP_COIL_DIRECTION         0x0001
#define PUMP_REG_SPEED              0x0000

#define PUMP_FORWARD                1
#define PUMP_REVERSE                0

void Pump_Init(void);

uint8_t Pump_SetSpeed(uint8_t addr, uint16_t speed);
uint8_t Pump_StartForward(uint8_t addr);
uint8_t Pump_StartReverse(uint8_t addr);
uint8_t Pump_Stop(uint8_t addr);

uint8_t Pump_RunForward(uint8_t addr, uint16_t speed);
uint8_t Pump_RunReverse(uint8_t addr, uint16_t speed);

void Pump_StopAll(void);

uint8_t Pump1_SetSpeed(uint16_t speed);
uint8_t Pump2_SetSpeed(uint16_t speed);

uint8_t Pump1_RunForward(uint16_t speed);
uint8_t Pump2_RunForward(uint16_t speed);

uint8_t Pump1_RunReverse(uint16_t speed);
uint8_t Pump2_RunReverse(uint16_t speed);

void Pump1_Stop(void);
void Pump2_Stop(void);

#endif
