#include "key.h"

// uint8_t key_scan(void)
// {
//     static uint8_t key_state = 0; // 0: 无按键, 1: 按键1按下, 2: 按键2按下

//     if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET) // Key1
//     {
//         vTaskDelay(pdMS_TO_TICKS(20)); // 消抖
//         if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET && key_state == 0)
//         {
//             key_state = 1;
//             return 1;
//         }
//     }
//     else if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET) // Key2
//     {
//         vTaskDelay(pdMS_TO_TICKS(20));
//         if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET && key_state == 0)
//         {
//             key_state = 2;
//             return 2;
//         }
//     }
//     else
//     {
//         key_state = 0; // 按键松开后才能再次触发
//     }

//     return 0;
// }

uint8_t key_scan(void)
{
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET)  // 按键按下，低电平有效
    {
        HAL_Delay(40);  // 按键消抖
        while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET);  // 等待按键松开
        HAL_Delay(40);
        return 1;  // 返回按键1
    }
    else if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET)
    {
        HAL_Delay(40);
        while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET);
        HAL_Delay(40);
        return 2;  // 返回按键2
    }
    return 0;  // 没有按键按下
}
// void key_scan_task(void const * argument)
// {
//     while(1)
//     {
//         uint8_t key = key_scan();
//         if (key == 1)
//         {
//             led_green(1);  // 按键1按下，点亮绿色LED
//             led_red(0);    // 熄灭红色LED
//             beep(0);
//         }
//         else if (key == 2)
//         {
//             led_red(1);    // 按键2按下，点亮红色LED
//             led_green(0);  // 熄灭绿色LED
//             beep(1);
//         }
//         vTaskDelay(100);  // 延时100ms
//     }
// }
extern osThreadId led_greenHandle;
void key_scan_task(void const * argument)
{
    while(1)
    {
        uint8_t key = key_scan();
        if (key == 1)
        {
            if(led_greenHandle != NULL)
            {
                vTaskDelete(led_greenHandle);
                led_greenHandle = NULL;
            }
            led_red(0);    // 熄灭红色LED
            beep(0);
        }
        else if (key == 2)
        {
            if(led_greenHandle == NULL)
            {
                osThreadDef(led_green, led_green_task, osPriorityLow, 0, 128);
                led_greenHandle = osThreadCreate(osThread(led_green), NULL);
            }
            led_red(1);    // 按键2按下，点亮红色LED
            led_green(0);  // 熄灭绿色LED
            beep(1);
        }
        vTaskDelay(pdMS_TO_TICKS(50));  // 延时50ms
    }
}