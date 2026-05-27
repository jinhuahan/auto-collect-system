#include "pump.h"
#include "rs485_pump.h"
#include "modbus.h"

#define MODBUS_FUNC_WRITE_COIL          0x05
#define MODBUS_FUNC_WRITE_REGISTER      0x06


#define MODBUS_COIL_ON_HIGH             0xFF
#define MODBUS_COIL_ON_LOW              0x00
#define MODBUS_COIL_OFF_HIGH            0x00
#define MODBUS_COIL_OFF_LOW             0x00

#define PUMP_RESPONSE_LEN               8
#define PUMP_TIMEOUT_MS                 1000


static uint8_t Pump_CheckResponse(uint8_t *tx_buf, uint8_t *rx_buf)
{
    uint16_t crc_calc;
    uint16_t crc_recv;
    uint8_t i;

   
    for (i = 0; i < 6; i++)
    {
        if (rx_buf[i] != tx_buf[i])
        {
            return PUMP_ERROR;
        }
    }

    crc_calc = Modbus_CRC16(rx_buf, 6);
    crc_recv = ((uint16_t)rx_buf[7] << 8) | rx_buf[6];

    if (crc_calc != crc_recv)
    {
        return PUMP_ERROR;
    }

    return PUMP_OK;
}

static uint8_t Pump_WriteRegister(uint8_t addr, uint16_t reg_addr, uint16_t value)
{
    uint8_t tx_buf[8];
    uint8_t rx_buf[8];
    uint16_t crc;

    tx_buf[0] = addr;
    tx_buf[1] = MODBUS_FUNC_WRITE_REGISTER;
    tx_buf[2] = (uint8_t)(reg_addr >> 8);
    tx_buf[3] = (uint8_t)(reg_addr & 0xFF);
    tx_buf[4] = (uint8_t)(value >> 8);
    tx_buf[5] = (uint8_t)(value & 0xFF);

    crc = Modbus_CRC16(tx_buf, 6);
    tx_buf[6] = (uint8_t)(crc & 0xFF);
    tx_buf[7] = (uint8_t)(crc >> 8);

    if (RS485_Pump_Send(tx_buf, 8) != HAL_OK)
    {
        return PUMP_ERROR;
    }

    if (RS485_Pump_Receive(rx_buf, PUMP_RESPONSE_LEN, PUMP_TIMEOUT_MS) != HAL_OK)
    {
        return PUMP_ERROR;
    }

    return Pump_CheckResponse(tx_buf, rx_buf);
}

static uint8_t Pump_WriteCoil(uint8_t addr, uint16_t coil_addr, uint8_t value)
{
    uint8_t tx_buf[8];
    uint8_t rx_buf[8];
    uint16_t crc;

    tx_buf[0] = addr;
    tx_buf[1] = MODBUS_FUNC_WRITE_COIL;
    tx_buf[2] = (uint8_t)(coil_addr >> 8);
    tx_buf[3] = (uint8_t)(coil_addr & 0xFF);

    if (value)
    {
        tx_buf[4] = MODBUS_COIL_ON_HIGH;
        tx_buf[5] = MODBUS_COIL_ON_LOW;
    }
    else
    {
        tx_buf[4] = MODBUS_COIL_OFF_HIGH;
        tx_buf[5] = MODBUS_COIL_OFF_LOW;
    }

    crc = Modbus_CRC16(tx_buf, 6);
    tx_buf[6] = (uint8_t)(crc & 0xFF);
    tx_buf[7] = (uint8_t)(crc >> 8);

    if (RS485_Pump_Send(tx_buf, 8) != HAL_OK)
    {
        return PUMP_ERROR;
    }

    if (RS485_Pump_Receive(rx_buf, PUMP_RESPONSE_LEN, PUMP_TIMEOUT_MS) != HAL_OK)
    {
        return PUMP_ERROR;
    }

    return Pump_CheckResponse(tx_buf, rx_buf);
}


void Pump_Init(void)
{
    RS485_Pump_SetReceiveMode();
    Pump_StopAll();
}



uint8_t Pump_SetSpeed(uint8_t addr, uint16_t speed)
{
    return Pump_WriteRegister(addr, PUMP_REG_SPEED, speed);
}



uint8_t Pump_StartForward(uint8_t addr)
{
    if (Pump_WriteCoil(addr, PUMP_COIL_DIRECTION, PUMP_FORWARD) != PUMP_OK)
    {
        return PUMP_ERROR;
    }

    HAL_Delay(10);

    if (Pump_WriteCoil(addr, PUMP_COIL_START_STOP, 1) != PUMP_OK)
    {
        return PUMP_ERROR;
    }

    return PUMP_OK;
}



uint8_t Pump_StartReverse(uint8_t addr)
{
    if (Pump_WriteCoil(addr, PUMP_COIL_DIRECTION, PUMP_REVERSE) != PUMP_OK)
    {
        return PUMP_ERROR;
    }

    HAL_Delay(10);

    if (Pump_WriteCoil(addr, PUMP_COIL_START_STOP, 1) != PUMP_OK)
    {
        return PUMP_ERROR;
    }

    return PUMP_OK;
}



uint8_t Pump_Stop(uint8_t addr)
{
    return Pump_WriteCoil(addr, PUMP_COIL_START_STOP, 0);
}



uint8_t Pump_RunForward(uint8_t addr, uint16_t speed)
{
    if (Pump_SetSpeed(addr, speed) != PUMP_OK)
    {
        return PUMP_ERROR;
    }

    HAL_Delay(10);

    return Pump_StartForward(addr);
}



uint8_t Pump_RunReverse(uint8_t addr, uint16_t speed)
{
    if (Pump_SetSpeed(addr, speed) != PUMP_OK)
    {
        return PUMP_ERROR;
    }

    HAL_Delay(10);

    return Pump_StartReverse(addr);
}



void Pump_StopAll(void)
{
    Pump_Stop(PUMP1_ADDR);
    HAL_Delay(10);
    Pump_Stop(PUMP2_ADDR);
}



uint8_t Pump1_SetSpeed(uint16_t speed)
{
    return Pump_SetSpeed(PUMP1_ADDR, speed);
}

uint8_t Pump2_SetSpeed(uint16_t speed)
{
    return Pump_SetSpeed(PUMP2_ADDR, speed);
}

uint8_t Pump1_RunForward(uint16_t speed)
{
    return Pump_RunForward(PUMP1_ADDR, speed);
}

uint8_t Pump2_RunForward(uint16_t speed)
{
    return Pump_RunForward(PUMP2_ADDR, speed);
}

uint8_t Pump1_RunReverse(uint16_t speed)
{
    return Pump_RunReverse(PUMP1_ADDR, speed);
}

uint8_t Pump2_RunReverse(uint16_t speed)
{
    return Pump_RunReverse(PUMP2_ADDR, speed);
}

void Pump1_Stop(void)
{
    Pump_Stop(PUMP1_ADDR);
}

void Pump2_Stop(void)
{
    Pump_Stop(PUMP2_ADDR);
}
