#include "key.h"
uint8_t brunning = 0;
uint8_t key_scan(void)
{
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET)  // 按键按下，低电平有效
    {
        HAL_Delay(40);  // 按键消抖
        while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7) == GPIO_PIN_RESET);  // 等待按键松开
        HAL_Delay(40);
        return 1;  // 返回按键1
    }
    else if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET)
    {
        HAL_Delay(40);
        while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) == GPIO_PIN_RESET);
        HAL_Delay(40);
        return 2;  // 返回按键2
    }
    return 0;  // 没有按键按下
}

void key_scan_task(void const * argument)
{
    while(1)
    {
        uint8_t key = key_scan();
        if (key == 1)
        {
            if(led_greenHandle == NULL)
            {
                create_led_green_task();
                if(beepHandle != NULL)
                {
                    vTaskDelete(beepHandle);  // 删除蜂鸣器警报任务
                    beepHandle = NULL;
                }
                brunning = 1;
                led_red(1);
                beep(0);  
                OLED_Clear();
                OLED_ShowString(1, 2, "Task Create!"); 
            }
            else if(led_greenHandle != NULL)
            {
                vTaskDelete(led_greenHandle);  // 删除绿色LED任务
                led_greenHandle = NULL;
                brunning = 0;
                led_green(0);
                led_red(0);
                beep(0);
                OLED_Clear();
                OLED_ShowString(1, 2, "Task Delete!"); 
            }
        }
        else if (key == 2)
        {
            if(led_greenHandle != NULL)
            {
                if(brunning)
                {
                    vTaskSuspend(led_greenHandle); // 暂停绿色LED任务
                    beep(0);
                    led_red(0);
                    led_green(0);    
                    brunning = 0;
                    OLED_Clear();
                    OLED_ShowString(1, 2, "Suspend!"); 
                }
                else
                {
                    vTaskResume(led_greenHandle); // 恢复绿色LED任务
                    beep(1);
                    led_red(1);
                    brunning = 1;
                    OLED_Clear();
                    OLED_ShowString(1, 2, "Running!"); 
                }
                
            }
            else
            {
                if (beepHandle == NULL)
                {
                    create_beep_task(); // 创建蜂鸣器警报任务
                }
                led_red(0);
                led_green(0);
                OLED_Clear();
                OLED_ShowString(1, 2, "No Task!");
            }
        
        }
        vTaskDelay(pdMS_TO_TICKS(50));  // 延时50ms
    }
}