
#include <cstdint>
#include <Arduino.h>
#include "Scheduler.h"
#include <cstdio>
#include "../hal/HardwareInterface.h"

void Scheduler::addTask(Task* task) {
    tasks.push_back(task);
}

void Scheduler::setup() {
    for (auto task : tasks) {
        task->setup();
    }
}

void Scheduler::loop() {
  for (auto task : tasks) {
    task->loop();
  }
}


void Scheduler::dispatchEvent(uint8_t eventId, void* data) {
    char buffer[50];
    snprintf(buffer, sizeof(buffer), "[Event] ID=0x%02X", eventId);
    
    // 尝试打印调试信息（注意：这里需要访问硬件接口）
    // 由于调度器没有直接访问硬件接口，我们需要临时处理
    
    // 遍历所有任务并分发事件
    for (auto task : tasks) {
        task->onEvent(eventId, data);
    }
}
