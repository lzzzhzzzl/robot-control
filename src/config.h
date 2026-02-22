
#pragma once
#include <cstdint>

// 事件类型定义
namespace Events {
    const uint8_t MOTOR_START = 0x01;
    const uint8_t MOTOR_STOP = 0x02;
    const uint8_t MOTOR_SET_SPEED = 0x03;
    const uint8_t TOUCH_EVENT = 0x10;
    const uint8_t WIFI_CONNECTED = 0x20;
    const uint8_t WIFI_DISCONNECTED = 0x21;
}

// 步进电机配置
const int NUM_MOTORS = 2; // 电机数量
const int STEPS_PER_REV = 512; // 28YBJ-48步进电机每转步数
const int MAX_SPEED = 1000; // 最大速度（步/秒）