#include "headfile.h"

void beep(uint8_t on)
{
    if(on)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET); // Assuming beep is connected to PB1
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
    }
}

void create_beep_task(void)
{
    osThreadDef(beep, beep_task, osPriorityLow, 0, 128);
    beepHandle = osThreadCreate(osThread(beep), NULL);
}

void beep_task(void const * argument)
{
    while(1)
    {
        beep(1);  // Turn on beep
        vTaskDelay(pdMS_TO_TICKS(100));  // Beep for 100ms
        beep(0);  // Turn off beep
        vTaskDelay(pdMS_TO_TICKS(100));  // Wait for 900ms before next beep
    }
}