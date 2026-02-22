#include "TouchControlTask.h"

TouchControlTask::TouchControlTask(HardwareInterface* hardware, int touchPin, int ledPin)
    : hardware(hardware), touchPin(touchPin), ledPin(ledPin), 
      lastStableState(HalPinStatus::LOW), lastTouchTime(0) {}

void TouchControlTask::setup() {
    hardware->pinMode(touchPin, HalPinMode::INPUT);
    hardware->pinMode(ledPin, HalPinMode::OUTPUT);
    hardware->digitalWrite(ledPin, HalPinStatus::LOW);
    hardware->println("TouchControlTask initialized");
}

void TouchControlTask::loop() {
    HalPinStatus currentTouchState = hardware->digitalRead(touchPin);
    unsigned long currentTime = hardware->millis();

    if (currentTouchState != lastStableState) {
        lastTouchTime = currentTime;
        lastStableState = currentTouchState;
    }

    if (currentTime - lastTouchTime > 50) {
        hardware->digitalWrite(ledPin, currentTouchState);
        
        if (currentTouchState == HalPinStatus::HIGH) {
            hardware->println("Touch detected! LED ON");
        } else {
            hardware->println("Touch released! LED OFF");
        }
    }
}

void TouchControlTask::onEvent(uint8_t eventId, void* data) {
    // 处理其他事件（如果需要）
}
