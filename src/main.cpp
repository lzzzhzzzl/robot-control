#include <Arduino.h>
#include "config.h"
#include "core/Scheduler.h"
#include "hal/ArduinoHal/ArduinoHardware.h"
#include "applications/WiFiManager/WiFiManagerTask.h"
#include "applications/WebServer/WebServerTask.h"
#include "applications/StepperMotor/StepperMotorTask.h"
#include "applications/TouchControl/TouchControlTask.h"

// 创建Arduino硬件对象
ArduinoHardware arduinoHardware;

// 创建调度器对象
Scheduler scheduler;

// 全局变量用于电机控制回调
StepperMotorTask* motor1Task = nullptr;
StepperMotorTask* motor2Task = nullptr;

// 定义电机控制引脚
int motor1Pins[] = {3, 4, 5, 6}; // 电机1 [A, B, C, D]
int motor2Pins[] = {7, 8, 9, 10}; // 电机2 [A, B, C, D]

void motorControlCallback(String direction) {
    int motor1Speed = 0;
    int motor2Speed = 0;
    
    // 使用 equals() 方法比较字符串
    if (direction.equals("forward")) {
        motor1Speed = -200;
        motor2Speed = -200;
    } else if (direction.equals("backward")) {
        motor1Speed = 200;
        motor2Speed = 200;
    } else if (direction.equals("left")) {
        motor1Speed = 200;
        motor2Speed = -200;
    } else if (direction.equals("right")) {
        motor1Speed = -200;
        motor2Speed = 200;
    } else if (direction.equals("stop")) {
        motor1Speed = 0;
        motor2Speed = 0;
    }
    
    // 创建事件数据结构
    struct MotorEventData {
        int motorId;
        int speed;
    };
    
    // 发送电机1事件
    MotorEventData* eventData1 = new MotorEventData{1, motor1Speed};
    scheduler.dispatchEvent(Events::MOTOR_SET_SPEED, eventData1);
    
    // 发送电机2事件
    MotorEventData* eventData2 = new MotorEventData{2, motor2Speed};
    scheduler.dispatchEvent(Events::MOTOR_SET_SPEED, eventData2);
    
    // 调试信息
    arduinoHardware.print("Direction: ");
    arduinoHardware.print(direction);
    arduinoHardware.print(" -> Motor1: ");
    arduinoHardware.print(motor1Speed);
    arduinoHardware.print(", Motor2: ");
    arduinoHardware.println(motor2Speed);
}

void setup() {
    // Serial.begin(115200);
    // Serial.println("System starting...");
    // while (!Serial){}; // 等待串口连接
    
    // 设置WiFi凭据（修改为您的网络凭据）
    const char* ssid = "test";
    const char* password = "123456";

    // 创建任务
    WiFiManagerTask* wifiTask = new WiFiManagerTask(&arduinoHardware, ssid, password);
    WebServerTask* webServerTask = new WebServerTask(&arduinoHardware, 80);
    motor1Task = new StepperMotorTask(&arduinoHardware, 1, motor1Pins);
    motor2Task = new StepperMotorTask(&arduinoHardware, 2, motor2Pins);
    // TouchControlTask* touchTask = new TouchControlTask(&arduinoHardware, 2, LED_BUILTIN);
    
    // 设置Web服务器回调
    webServerTask->setMotorControlCallback(motorControlCallback);
    
    // 添加任务到调度器
    scheduler.addTask(wifiTask);
    scheduler.addTask(webServerTask);
    scheduler.addTask(motor1Task);
    scheduler.addTask(motor2Task);
    // scheduler.addTask(touchTask);
    
    // 初始化所有任务
    scheduler.setup();
    
    // Serial.println("System initialized with WiFi motor control");
}

void loop() {
    // 运行调度器
    scheduler.loop();
}