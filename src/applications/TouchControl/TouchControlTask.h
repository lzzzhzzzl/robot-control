#pragma once
#include "../../core/Task.h"
#include "../../hal/HardwareInterface.h"

class TouchControlTask : public Task {
public:
    TouchControlTask(HardwareInterface* hardware, int touchPin, int ledPin);
    
    void setup() override;
    void loop() override;
    void onEvent(uint8_t eventId, void* data) override;
    
private:
    HardwareInterface* hardware;
    int touchPin;
    int ledPin;
    HalPinStatus lastStableState;
    unsigned long lastTouchTime;
};
