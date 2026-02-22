#include "hal/MockHal/MockHardware.h"
#include "core/Scheduler.h"
#include "applications/TouchControl/TouchControlTask.h"

int main() {
    // 创建模拟硬件对象
    MockHardware mockHardware;
    
    // 创建调度器对象
    Scheduler scheduler;
    
    // 创建触摸控制任务
    // 触摸传感器模拟连接到引脚2，LED模拟连接到引脚13
    TouchControlTask* touchTask = new TouchControlTask(&mockHardware, 2, 13);
    
    // 添加任务到调度器
    scheduler.addTask(touchTask);
    
    // 初始化所有任务
    scheduler.setup();
    
    // 模拟运行100个循环
    for (int i = 0; i < 100; i++) {
        scheduler.loop();
    }

    return 0;
}
