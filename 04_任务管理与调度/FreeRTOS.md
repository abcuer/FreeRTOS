前后台模式 状态机模式 多任务模式

1. 堆：一块内存空间，可以从中分配一块小buffer，用完再放回去
2. 栈：一块内存空间，CPU的SP寄存器指向它，可用于函数调用，局部变量，多任务系统里保存现场
3. mDelay(): 阻塞性延时
   vTaskDelay(): 非阻塞性延时，在延时期间将任务挂起，让CPU执行其他任务
   #define   1000   // 这里是1 Tick = 1ms
    vTaskDelay(pdMS_TO_TICKS(50));     // 延时 50ms（自动算成 Tick 数）
4. 任务状态：
 - ready 就绪状态，随时可以运行
 - running 运行状态，正在运行
 - blocked 阻塞状态，等待某些事件运行
 - suspended 挂起(暂停)状态，被挂起，不能运行
 - ready和running随时可以切换
5. vTaskDelay()函数，会让该任务进入blocked 阻塞状态，此时不参与CPU任务调度，节省资源
6. vTaskSuspend()函数，会让该任务进入suspended 挂起状态，此时不参与CPU任务调度，节省资源
7. vTaskResume()函数，将任务从suspend暂停状态恢复成ready就绪状态
![任务状态关系](.\Src\1.png)

8. 任务管理与调度：通过链表实现
- 相同优先级任务轮流执行
- 高优先级任务先执行
- 高优先级任务未执行完，低优先级任务无法执行；高优先级任务就绪会马上运行
- 多个高优先级任务会轮流执行 