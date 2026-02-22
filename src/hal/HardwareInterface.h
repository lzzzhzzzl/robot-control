#pragma once
#include <cstdint>
#include <api/String.h>

// 定义通用硬件引脚模式枚举
// 避免与特定平台（如Arduino）的枚举冲突
enum class HalPinMode : uint8_t {
    INPUT = 0,      // 输入模式
    OUTPUT = 1,     // 输出模式
    INPUT_PULLUP = 2 // 上拉输入模式
};

// 定义通用引脚状态枚举
enum class HalPinStatus : uint8_t {
    LOW = 0,    // 低电平
    HIGH = 1    // 高电平
};

class HardwareInterface {
public:
    virtual void pinMode(uint8_t pin, HalPinMode mode) = 0;         // 设置引脚模式
    virtual void digitalWrite(uint8_t pin, HalPinStatus value) = 0; // 设置引脚输出状态
    virtual HalPinStatus digitalRead(uint8_t pin) = 0;              // 读取引脚状态
    virtual unsigned long millis() = 0;            // 获取系统运行时间（毫秒）
    virtual void delay(unsigned long ms) = 0;      // 延时（毫秒）
    virtual void print(const char* message) = 0;   // 打印消息（不带换行）
    virtual void println(const char* message) = 0; // 打印消息（带换行）
    virtual void print(int value) = 0;
    virtual void println(int value) = 0;
    virtual void print(unsigned long value) = 0;
    virtual void println(unsigned long value) = 0;
    virtual void print(String value) = 0;
    virtual void println(String value) = 0;

    // 虚析构函数，确保派生类正确销毁
    virtual ~HardwareInterface() = default;
};
