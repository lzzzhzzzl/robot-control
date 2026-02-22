// WiFiManagerTask.h
#pragma once
#include "../../core/Task.h"
#include "../../hal/HardwareInterface.h"
#include <WiFiS3.h>

class WiFiManagerTask : public Task {
public:
    enum State { DISCONNECTED, CONNECTING, CONNECTED };
    
    WiFiManagerTask(HardwareInterface* hardware, const char* ssid, const char* password);
    
    void setup() override;
    void loop() override;
    void onEvent(uint8_t eventId, void* data) override;
    
    bool isConnected() const;
    IPAddress getIP() const;
    
private:
    HardwareInterface* hardware;
    const char* ssid;
    const char* password;
    State currentState;
    IPAddress ip;
    unsigned long lastCheckTime;
    unsigned long connectionStartTime;
};
