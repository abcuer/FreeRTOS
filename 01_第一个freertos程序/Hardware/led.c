#include "FreeRTOS.h"
#include "task.h"
#include "main.h"

void led_green_task(void const * argument)
{
    while(1)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_11); // Assuming green LED is connected to PB0
        vTaskDelay(100); // Delay for 500 ms
    }
}
void led_red_task(void const * argument)
{
    while(1)
    {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_10); // Assuming green LED is connected to PB0
        vTaskDelay(1000); // Delay for 500 ms
    }
}