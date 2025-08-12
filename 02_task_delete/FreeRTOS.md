前后台模式 状态机模式 多任务模式

1. 堆：一块内存空间，可以从中分配一块小buffer，用完再放回去
2. 栈：一块内存空间，CPU的SP寄存器指向它，可用于函数调用，局部变量，多任务系统里保存现场
3. mDelay(): 阻塞性延时
   vTaskDelay(): 非阻塞性延时，在延时期间将任务挂起，让CPU执行其他任务
   #define   1000   // 这里是1 Tick = 1ms
    vTaskDelay(pdMS_TO_TICKS(50));     // 延时 50ms（自动算成 Tick 数）