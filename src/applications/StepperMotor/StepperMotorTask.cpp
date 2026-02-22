#include <stdlib.h>
#include <cstdio>
#include <api/Common.h>
#include "StepperMotorTask.h"

// 双相励磁驱动序列
const HalPinStatus STEP_SEQUENCE[4][4] = {
    { HalPinStatus::HIGH, HalPinStatus::HIGH, HalPinStatus::LOW,  HalPinStatus::LOW  }, // 步骤0: A, B
    { HalPinStatus::LOW,  HalPinStatus::HIGH, HalPinStatus::HIGH, HalPinStatus::LOW  }, // 步骤1: B, C
    { HalPinStatus::LOW,  HalPinStatus::LOW,  HalPinStatus::HIGH, HalPinStatus::HIGH }, // 步骤2: C, D
    { HalPinStatus::HIGH, HalPinStatus::LOW,  HalPinStatus::LOW,  HalPinStatus::HIGH }  // 步骤3: D, A
};

StepperMotorTask::StepperMotorTask(HardwareInterface* hardware, int motorId, int motorPins[4])
    : hardware(hardware), motorId(motorId), currentSpeed(0), 
      currentStep(0), lastStepTime(0), isRunning(false) {
    // 复制电机引脚配置
    for (int i = 0; i < 4; i++) {
        this->motorPins[i] = motorPins[i];
    }
}

void StepperMotorTask::setup() {
    // 设置电机控制引脚
    for (int i = 0; i < 4; i++) {
        hardware->pinMode(motorPins[i], HalPinMode::OUTPUT);
        hardware->digitalWrite(motorPins[i], HalPinStatus::LOW);
    }
    
    hardware->print("StepperMotorTask ");
    hardware->print(motorId);
    hardware->println(" initialized");
}

void StepperMotorTask::loop() {
    if (currentSpeed == 0) {
        if (isRunning) stopMotor();
        return;
    }

    unsigned long currentTime = hardware->millis();
    
    // 固定速度间隔（3ms）
    if (currentTime - lastStepTime >= 3) {
        lastStepTime = currentTime;
        
        // 应用步进序列
        applyStep();
        
        // 方向控制
        if (currentSpeed > 0) {
            currentStep = (currentStep + 1) % 4;
        } else {
            currentStep = (currentStep + 3) % 4;
        }
        
        isRunning = true;
    }
}

void StepperMotorTask::onEvent(uint8_t eventId, void* data) {
    if (eventId == Events::MOTOR_SET_SPEED) {
        // 解析事件数据
        MotorEventData* eventData = static_cast<MotorEventData*>(data);
        if (eventData->motorId == this->motorId) {
            setSpeed(eventData->speed);
        }
        delete eventData; // 释放内存
    }
}
// StepperMotorTask.cpp
void StepperMotorTask::setSpeed(int speed) {
    // 只接受三个速度值：-200, 0, 200
    if (speed != -200 && speed != 0 && speed != 200) {
        return;
    }
    
    currentSpeed = speed;
    
    if (speed == 0) {
        stopMotor();
    } else {
        // 添加方向调试
        hardware->print("Motor ");
        hardware->print(motorId);
        hardware->print(" direction: ");
        hardware->println(speed > 0 ? "FWD" : "REV");
    }
}

void StepperMotorTask::applyStep() {
    for (int i = 0; i < 4; i++) {
        hardware->digitalWrite(motorPins[i], STEP_SEQUENCE[currentStep][i]);
    }
}

void StepperMotorTask::stopMotor() {
    // 停止时将所有相置低
    for (int i = 0; i < 4; i++) {
        hardware->digitalWrite(motorPins[i], HalPinStatus::LOW);
    }
    isRunning = false;
    
    hardware->print("Motor ");
    hardware->print(motorId);
    hardware->println(" stopped");
}
