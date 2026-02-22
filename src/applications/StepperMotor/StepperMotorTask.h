#pragma once
#include "../../config.h"
#include "../../core/Task.h"
#include "../../hal/HardwareInterface.h"

class StepperMotorTask : public Task {
public:
    static const uint8_t SPEED_EVENT = 0x01; // 添加事件常量
    
    StepperMotorTask(HardwareInterface* hardware, int motorId, int motorPins[4]);
    
    void setup() override;
    void loop() override;
    void onEvent(uint8_t eventId, void* data) override;
    
    void setSpeed(int speed); // -100 到 100
    
private:
    HardwareInterface* hardware;
    int motorId;
    int motorPins[4];            // 电机控制引脚 [A, B, C, D]
    int currentSpeed;            // 当前速度（-100 到 100）
    int currentStep;             // 当前步进序号（0-3）
    unsigned long lastStepTime;  // 上一次步进时间
    bool isRunning;              // 电机是否在运行
    
    void applyStep();
    void stopMotor();
};

// 创建事件数据结构
struct MotorEventData {
    int motorId;
    int speed;
};