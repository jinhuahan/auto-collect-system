#include "pressure.h"
#include "rs485_pressure.h"
#include "modbus.h"

void PressureSensor_Init(void)
{
	  RS485_Pressure_SetReceiveMode();
}

uint8_t PressureSensor_Read(float *pressure_mpa)
{
    uint8_t tx_buf[8];
    uint8_t rx_buf[7];
    uint16_t crc;
    uint16_t crc_calc;
    uint16_t crc_recv;
    uint16_t raw_value;

    if (pressure_mpa == NULL)
    {
        return PRESSURE_READ_ERROR;
    }
    tx_buf[0] = PRESSURE_SENSOR_ADDR;
    tx_buf[1] = PRESSURE_FUNCTION_CODE;
    tx_buf[2] = (uint8_t)(PRESSURE_REGISTER_ADDR >> 8);
    tx_buf[3] = (uint8_t)(PRESSURE_REGISTER_ADDR & 0xFF);
    tx_buf[4] = 0x00;
    tx_buf[5] = 0x01;

    crc = Modbus_CRC16(tx_buf, 6);
    tx_buf[6] = (uint8_t)(crc & 0xFF);
    tx_buf[7] = (uint8_t)(crc >> 8);
		 if (RS485_Pressure_Send(tx_buf, 8) != HAL_OK)
    {
        return PRESSURE_READ_ERROR;
    }
		 if (RS485_Pressure_Receive(rx_buf, 7, 1000) != HAL_OK)
    {
        return PRESSURE_READ_ERROR;
    }
     if (rx_buf[0] != PRESSURE_SENSOR_ADDR)
    {
        return PRESSURE_READ_ERROR;
    }

    if (rx_buf[1] != PRESSURE_FUNCTION_CODE)
    {
        return PRESSURE_READ_ERROR;
    }

    if (rx_buf[2] != 0x02)
    {
        return PRESSURE_READ_ERROR;
    }
		 crc_calc = Modbus_CRC16(rx_buf, 5);
    crc_recv = ((uint16_t)rx_buf[6] << 8) | rx_buf[5];

    if (crc_calc != crc_recv)
    {
        return PRESSURE_READ_ERROR;
    }
		raw_value = ((uint16_t)rx_buf[3] << 8) | rx_buf[4];
    *pressure_mpa = raw_value / PRESSURE_SCALE;

    return PRESSURE_READ_OK;
}
