#include "emergency.h"
#include "pressure.h"
#include "valve.h"
#include "pump.h"

static volatile uint8_t emergency_triggered = EMERGENCY_NOT_TRIGGERED;
static volatile uint8_t emergency_handled = 0;

static float pressure_threshold = PRESSURE_LIMIT_DEFAULT;
static float last_pressure = 0.0f;
#define PRESSURE_CHECK_INTERVAL_MS      1000


void Emergency_Init(void)
{
    emergency_triggered = EMERGENCY_NOT_TRIGGERED;
    emergency_handled = 0;

    pressure_threshold = PRESSURE_LIMIT_DEFAULT;
    last_pressure = 0.0f;
}
void Emergency_Check(void)
{
    static uint32_t last_check_time = 0;
    uint32_t now_time;
    float pressure;

    if (emergency_triggered == EMERGENCY_TRIGGERED)
    {
        return;
    }

    now_time = HAL_GetTick();

    if ((now_time - last_check_time) < PRESSURE_CHECK_INTERVAL_MS)
    {
        return;
    }

    last_check_time = now_time;

    if (PressureSensor_Read(&pressure) == PRESSURE_READ_OK)
    {
        last_pressure = pressure;

        if (pressure > pressure_threshold)
        {
            Emergency_Trigger();
        }
    }
    else
    {
		}
}
void Emergency_Trigger(void)
{
    emergency_triggered = EMERGENCY_TRIGGERED;
}

void Emergency_Handle(void)
{
    if (emergency_triggered != EMERGENCY_TRIGGERED)
    {
        return;
    }
 if (emergency_handled == 0)
    {
        emergency_handled = 1;
			  Pump_StopAll();
			  Valve_AllOff();
    }
		Valve_AllOff();
}
void Emergency_Clear(void)
{
    emergency_triggered = EMERGENCY_NOT_TRIGGERED;
    emergency_handled = 0;
}


uint8_t Emergency_IsTriggered(void)
{
    return emergency_triggered;
}


void Emergency_SetPressureThreshold(float threshold)
{
    pressure_threshold = threshold;
}


float Emergency_GetLastPressure(void)
{
    return last_pressure;
}

