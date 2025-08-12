#ifndef _headfile_h
#define _headfile_h

#include "stm32f1xx_hal.h"

#include "math.h"
#include "stdio.h"
#include "string.h"
#include "stdint.h"
#include "stdlib.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "cmsis_os.h"

#include "main.h"
#include "gpio.h"

#include "led.h"
#include "beep.h"
#include "key.h"
#include "OLED.h"

extern osThreadId led_greenHandle;
extern osThreadId beepHandle;

#endif