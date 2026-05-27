#ifndef __VALVE_H
#define __VALVE_H

#include "main.h"

#define VALVE_COUNT     4

#define VALVE_ON        1
#define VALVE_OFF       0

void Valve_Init(void);

void Valve_Open(uint8_t index);
void Valve_Close(uint8_t index);
void Valve_Set(uint8_t index, uint8_t state);
void Valve_SetStates(uint8_t *states, uint8_t len);
void Valve_AllOff(void);

#endif
