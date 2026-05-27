#include "level_sensor.h"
typedef struct
{
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
} LevelSensorPin_t;
static LevelSensorPin_t level_sensor_pins[LEVEL_SENSOR_COUNT] =
{
    {GPIOF, GPIO_PIN_4},
    {GPIOF, GPIO_PIN_5}
};
void LevelSensor_Init(void)
{
    
}
uint8_t LevelSensor_Read(uint8_t index)
{
    if (index >= LEVEL_SENSOR_COUNT)
    {
        return GPIO_PIN_SET;
    }

    return HAL_GPIO_ReadPin(
        level_sensor_pins[index].GPIOx,
        level_sensor_pins[index].GPIO_Pin
    );
}
uint8_t LevelSensor_IsWaterDetected(uint8_t index)
{
    if (LevelSensor_Read(index) == GPIO_PIN_RESET)
    {
        return LEVEL_HAS_WATER;
    }
    else
    {
        return LEVEL_NO_WATER;
    }
}
uint8_t LevelSensor1_IsWaterDetected(void)
{
    return LevelSensor_IsWaterDetected(0);
}
uint8_t LevelSensor2_IsWaterDetected(void)
{
    return LevelSensor_IsWaterDetected(1);
}