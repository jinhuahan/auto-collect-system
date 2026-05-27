#include "rs485_pump.h"


void RS485_Pump_SetSendMode(void)
{
    HAL_GPIO_WritePin(rs485pump_GPIO_Port,
                      rs485pump_Pin,
                      GPIO_PIN_SET);
}

void RS485_Pump_SetReceiveMode(void)
{
    HAL_GPIO_WritePin(rs485pump_GPIO_Port,
                      rs485pump_Pin,
                      GPIO_PIN_RESET);
}

HAL_StatusTypeDef RS485_Pump_Send(uint8_t *data, uint16_t len)
{
    HAL_StatusTypeDef status;

    RS485_Pump_SetSendMode();

    HAL_Delay(1);

    status = HAL_UART_Transmit(&huart2, data, len, 1000);

    
    while (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_TC) == RESET)
    {
    }

    RS485_Pump_SetReceiveMode();

    return status;
}

HAL_StatusTypeDef RS485_Pump_Receive(uint8_t *data, uint16_t len, uint32_t timeout)
{
    RS485_Pump_SetReceiveMode();

    return HAL_UART_Receive(&huart2, data, len, timeout);
}
