#pragma once
#include <Arduino.h>
#include <api/String.h>
#include "../HardwareInterface.h"

class ArduinoHardware : public HardwareInterface {
public:
    void pinMode(uint8_t pin, HalPinMode mode) override {
        // 将通用的HalPinMode转换为Arduino的PinMode
        PinMode arduinoMode;
        switch (mode) {
            case HalPinMode::INPUT:
                arduinoMode = INPUT;
                break;
            case HalPinMode::OUTPUT:
                arduinoMode = OUTPUT;
                break;
            case HalPinMode::INPUT_PULLUP:
                arduinoMode = INPUT_PULLUP;
                break;
            default:
                arduinoMode = INPUT; // 默认设为输入模式
        }
        ::pinMode(pin, arduinoMode);
    }

    void digitalWrite(uint8_t pin, HalPinStatus value) override {
        // 将通用的HalPinStatus转换为Arduino的PinStatus
        PinStatus arduinoValue = (value == HalPinStatus::HIGH) ? HIGH : LOW;
        ::digitalWrite(pin, arduinoValue);
    }

    HalPinStatus digitalRead(uint8_t pin) override {
        // 读取Arduino的PinStatus并转换为我们通用的枚举
        PinStatus status = ::digitalRead(pin);
        return (status == HIGH) ? HalPinStatus::HIGH : HalPinStatus::LOW;
    }

    unsigned long millis() override {
        return ::millis();
    }

    void delay(unsigned long ms) override {
        ::delay(ms);
    }

    void print(const char* message) override {
        // Serial.print(message);
    }
    
    void println(const char* message) override {
        // Serial.println(message);
    }
    
    void print(int value) override {
        // Serial.print(value);
    }
    
    void println(int value) override {
        // Serial.println(value);
    }
    
    void print(unsigned long value) override {
        // Serial.print(value);
    }
    
    void println(unsigned long value) override {
        // Serial.println(value);
    }

    void print(String value) override {
        // Serial.print(value);
    }
    
    void println(String value) override {
        // Serial.println(value);
    }
};
