#pragma once
#include <cstdint>

class Task {
public:

    virtual void setup() = 0;

    virtual void loop() = 0;

    virtual void onEvent(uint8_t eventId, void* data) = 0;
    
    // 虚析构函数，确保派生类正确销毁
    virtual ~Task() = default;
};
