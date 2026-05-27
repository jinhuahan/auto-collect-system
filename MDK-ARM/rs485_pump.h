#ifndef __RS485_PUMP_H
#define __RS485_PUMP_H

#include "main.h"
#include "usart.h"

void RS485_Pump_SetSendMode(void);
void RS485_Pump_SetReceiveMode(void);

HAL_StatusTypeDef RS485_Pump_Send(uint8_t *data, uint16_t len);
HAL_StatusTypeDef RS485_Pump_Receive(uint8_t *data, uint16_t len, uint32_t timeout);

#endif
