#pragma once
#include "../HardwareInterface.h"
#include <cstdint>
#include <iostream>
#include <chrono>
#include <api/String.h>


class MockHardware : public HardwareInterface {
public:
    void pinMode(uint8_t pin, HalPinMode mode) override {
        const char* modeStr = "";
        switch (mode) {
            case HalPinMode::INPUT: modeStr = "INPUT"; break;
            case HalPinMode::OUTPUT: modeStr = "OUTPUT"; break;
            case HalPinMode::INPUT_PULLUP: modeStr = "INPUT_PULLUP"; break;
        }
        std::cout << "[HAL] pinMode(" << (int)pin << ", " << modeStr << ")\n";
    }

    void digitalWrite(uint8_t pin, HalPinStatus value) override {
        const char* valueStr = (value == HalPinStatus::HIGH) ? "HIGH" : "LOW";
        std::cout << "[HAL] digitalWrite(" << (int)pin << ", " << valueStr << ")\n";
    }

    HalPinStatus digitalRead(uint8_t pin) override {
        // 模拟触摸输入：每隔10次循环返回一次HIGH
        static int counter = 0;
        counter++;
        if (counter % 10 == 0) {
            return HalPinStatus::HIGH;
        }
        return HalPinStatus::LOW;
    }

    unsigned long millis() override {
        static auto start = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
    }

    void delay(unsigned long ms) override {
        std::cout << "[HAL] delay(" << ms << "ms)\n";
    }

    void print(const char* message) override {
        std::cout << message;
    }
    
    void println(const char* message) override {
        std::cout << message << std::endl;
    }
    
    void print(int value) override {
        std::cout << value;
    }
    
    void println(int value) override {
        std::cout << value << std::endl;
    }
    
    void print(unsigned long value) override {
        std::cout << value;
    }
    
    void println(unsigned long value) override {
        std::cout << value << std::endl;
    }

    void print(String value) override {
        std::cout << value;
    }
    
    void println(String value) override {
        std::cout << value;
    }
};
