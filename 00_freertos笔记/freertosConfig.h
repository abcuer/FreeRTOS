/* USER CODE BEGIN Header */
/*
 * FreeRTOS Kernel V10.3.1
 * 部分版权 © 2017 Amazon.com, Inc.
 * 部分版权 © 2019 STMicroelectronics, Inc.
 * 使用 MIT 许可证，允许免费使用、修改和分发
 *
 * http://www.FreeRTOS.org
 * http://aws.amazon.com/freertos
 *
 * 1 tab == 4 spaces!
 */
/* USER CODE END Header */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/*-----------------------------------------------------------
 * 应用程序特定的 FreeRTOS 配置
 * 可以根据具体硬件和应用需求调整
 * 官方说明：http://www.freertos.org/a00110.html
 *----------------------------------------------------------*/

/* USER CODE BEGIN Includes */
/* 可以在这里添加额外的头文件 */
/* USER CODE END Includes */

/* 仅在使用 C 编译器时包含 */
#if defined(__ICCARM__) || defined(__CC_ARM) || defined(__GNUC__)
  #include <stdint.h>
  extern uint32_t SystemCoreClock;  // 系统核心时钟频率（Hz）
  void xPortSysTickHandler(void);   // SysTick 中断处理函数
#endif

/* 是否启用浮点运算单元 (FPU) 支持，0 = 不启用，1 = 启用 */
#define configENABLE_FPU                         0

/* 是否启用内存保护单元 (MPU) 支持，0 = 不启用，1 = 启用 */
#define configENABLE_MPU                         0

/* ======= 基本调度器配置 ======= */
#define configUSE_PREEMPTION                     1   // 1 = 启用抢占式调度
#define configSUPPORT_STATIC_ALLOCATION          1   // 1 = 支持静态内存分配
#define configSUPPORT_DYNAMIC_ALLOCATION         1   // 1 = 支持动态内存分配
#define configUSE_IDLE_HOOK                      0   // 1 = 启用 Idle 钩子函数
#define configUSE_TICK_HOOK                      0   // 1 = 启用 Tick 钩子函数
#define configCPU_CLOCK_HZ                       ( SystemCoreClock ) // CPU 时钟频率
#define configTICK_RATE_HZ                       ((TickType_t)1000)  // 系统节拍频率(Hz)
#define configMAX_PRIORITIES                     ( 7 )   // 最大任务优先级数
#define configMINIMAL_STACK_SIZE                 ((uint16_t)128)  // 空闲任务的最小堆栈大小（字节）
#define configTOTAL_HEAP_SIZE                    ((size_t)3072)    // 系统堆大小（字节）
#define configMAX_TASK_NAME_LEN                  ( 16 ) // 任务名最大长度
#define configUSE_16_BIT_TICKS                   0     // 1 = Tick 计数器用 16 位，0 = 用 32 位
#define configUSE_MUTEXES                        1     // 1 = 启用互斥量支持
#define configQUEUE_REGISTRY_SIZE                8     // 队列注册表大小（用于调试）
#define configUSE_PORT_OPTIMISED_TASK_SELECTION  1     // 1 = 启用优化的任务选择（与硬件架构有关）

/* 消息缓冲区长度类型定义（默认 size_t） */
#define configMESSAGE_BUFFER_LENGTH_TYPE         size_t

/* ======= 协程配置 ======= */
#define configUSE_CO_ROUTINES                    0   // 1 = 启用协程
#define configMAX_CO_ROUTINE_PRIORITIES          ( 2 ) // 协程最大优先级数

/* ======= API 函数可用性控制 ======= */
#define INCLUDE_vTaskPrioritySet             1 // 1 = 允许使用 vTaskPrioritySet()
#define INCLUDE_uxTaskPriorityGet            1 // 允许使用 uxTaskPriorityGet()
#define INCLUDE_vTaskDelete                  1 // 允许使用 vTaskDelete()
#define INCLUDE_vTaskCleanUpResources        0 // 不使用 vTaskCleanUpResources()
#define INCLUDE_vTaskSuspend                 1 // 允许使用 vTaskSuspend()
#define INCLUDE_vTaskDelayUntil              0 // 不使用 vTaskDelayUntil()
#define INCLUDE_vTaskDelay                   1 // 允许使用 vTaskDelay()
#define INCLUDE_xTaskGetSchedulerState       1 // 允许使用 xTaskGetSchedulerState()

/* ======= Cortex-M 特定配置 ======= */
#ifdef __NVIC_PRIO_BITS
 #define configPRIO_BITS         __NVIC_PRIO_BITS // NVIC 优先级位数
#else
 #define configPRIO_BITS         4                // 默认 4 位优先级
#endif

/* 最低可设置的中断优先级（数字越大优先级越低） */
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY   15

/* 可调用 FreeRTOS 安全 API 的最高中断优先级（数字越小优先级越高） */
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5

/* 内核使用的中断优先级（移位运算适配 NVIC 位数） */
#define configKERNEL_INTERRUPT_PRIORITY \
        ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

/* FreeRTOS API 可用的最高中断优先级（不能为 0） */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
        ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )

/* 断言宏：如果 x 为假，则关闭中断并死循环 */
#define configASSERT( x ) if ((x) == 0) {taskDISABLE_INTERRUPTS(); for( ;; );}

/* 将 FreeRTOS 的中断处理函数映射到 CMSIS 标准名字 */
#define vPortSVCHandler    SVC_Handler
#define xPortPendSVHandler PendSV_Handler
/* SysTick_Handler 的映射在使用 STM32Cube HAL 时注释掉，防止冲突 */
/* #define xPortSysTickHandler SysTick_Handler */

#endif /* FREERTOS_CONFIG_H */
