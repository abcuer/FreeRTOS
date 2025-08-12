#include "headfile.h"
void led_green(uint8_t on)
{
    if(on)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET); // Assuming green LED is connected to PB11
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
    }
}

void led_red(uint8_t on)
{
    if(on)
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_RESET); // Assuming red LED is connected to PA10
    }
    else
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, GPIO_PIN_SET);
    }
}

void create_led_green_task(void)
{ 
    osThreadDef(led_green, led_green_task, osPriorityLow, 0, 128);
    led_greenHandle = osThreadCreate(osThread(led_green), NULL);
}

void led_green_task(void const * argument)
{
    while(1)
    {
        led_green(1);  // Turn on green LED
        vTaskDelay(pdMS_TO_TICKS(50));  // Delay for 500ms
        led_green(0);  // Turn off green LED
        vTaskDelay(pdMS_TO_TICKS(50));  // Delay for 500ms
    }
}

