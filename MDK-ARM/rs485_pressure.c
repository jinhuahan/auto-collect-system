#include "rs485_pressure.h"

void RS485_Pressure_SetSendMode(void)
{
    HAL_GPIO_WritePin(rs485pressure_GPIO_Port,
                      rs485pressure_Pin,
                      GPIO_PIN_SET);
}

void RS485_Pressure_SetReceiveMode(void)
{
    HAL_GPIO_WritePin(rs485pressure_GPIO_Port,
                      rs485pressure_Pin,
                      GPIO_PIN_RESET);
}

HAL_StatusTypeDef RS485_Pressure_Send(uint8_t *data, uint16_t len)
{
    HAL_StatusTypeDef status;

    RS485_Pressure_SetSendMode();
    HAL_Delay(1);

    status = HAL_UART_Transmit(&huart1, data, len, 1000);

    while (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_TC) == RESET)
    {
    }

    RS485_Pressure_SetReceiveMode();

    return status;
}

HAL_StatusTypeDef RS485_Pressure_Receive(uint8_t *data, uint16_t len, uint32_t timeout)
{
    RS485_Pressure_SetReceiveMode();

    return HAL_UART_Receive(&huart1, data, len, timeout);
}
