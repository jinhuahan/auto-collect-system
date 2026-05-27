#ifndef __RS485_PRESSURE_H
#define __RS485_PRESSURE_H

#include "main.h"
#include "usart.h"

void RS485_Pressure_SetSendMode(void);
void RS485_Pressure_SetReceiveMode(void);

HAL_StatusTypeDef RS485_Pressure_Send(uint8_t *data, uint16_t len);
HAL_StatusTypeDef RS485_Pressure_Receive(uint8_t *data, uint16_t len, uint32_t timeout);

#endif
