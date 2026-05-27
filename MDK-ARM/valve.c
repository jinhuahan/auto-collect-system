#include "valve.h"

typedef struct
{
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
} ValvePin_t;
static ValvePin_t valve_pins[VALVE_COUNT] =
{
    {GPIOF, GPIO_PIN_0},
    {GPIOF, GPIO_PIN_1},
    {GPIOF, GPIO_PIN_2},
    {GPIOF, GPIO_PIN_3}
};
void Valve_Init(void)
{
    Valve_AllOff();
}
void Valve_Open(uint8_t index)
{
    if (index >= VALVE_COUNT)
    {
        return;
    }

    HAL_GPIO_WritePin(
        valve_pins[index].GPIOx,
        valve_pins[index].GPIO_Pin,
        GPIO_PIN_RESET
    );
}
void Valve_Close(uint8_t index)
{
    if (index >= VALVE_COUNT)
    {
        return;
    }

    HAL_GPIO_WritePin(
        valve_pins[index].GPIOx,
        valve_pins[index].GPIO_Pin,
        GPIO_PIN_SET
    );
}
void Valve_Set(uint8_t index, uint8_t state)
{
    if (state == VALVE_ON)
    {
        Valve_Open(index);
    }
    else
    {
        Valve_Close(index);
    }
}
void Valve_SetStates(uint8_t *states, uint8_t len)
{
    uint8_t i;

    if (states == NULL)
    {
        return;
    }

    if (len > VALVE_COUNT)
    {
        len = VALVE_COUNT;
    }

    for (i = 0; i < len; i++)
    {
        Valve_Set(i, states[i]);
    }
}
void Valve_AllOff(void)
{
    uint8_t i;

    for (i = 0; i < VALVE_COUNT; i++)
    {
        Valve_Close(i);
    }
}
