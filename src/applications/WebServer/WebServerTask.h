#pragma once
#include "../../core/Task.h"
#include "../../core/Scheduler.h"
#include "../../hal/HardwareInterface.h"
#include <WiFiS3.h>

class WebServerTask : public Task {
public:
    WebServerTask(HardwareInterface* hardware, int port);
    
    void setup() override;
    void loop() override;
    void onEvent(uint8_t eventId, void* data) override;
    
    void setMotorControlCallback(void (*callback)(String direction));
    
private:
    HardwareInterface* hardware;
    WiFiServer server;
    void (*motorControlCallback)(String direction);
    
    void handleClient(WiFiClient client);
    void sendControlPage(WiFiClient client);
};
