#pragma once
#include <vector>
#include "Task.h"

class Scheduler {
public:

    void addTask(Task* task);

    void setup();

    void loop();

    void dispatchEvent(uint8_t eventId, void* data = nullptr);
    
private:
    std::vector<Task*> tasks; // 存储所有任务的列表
};
