#include "WiFiManagerTask.h"
// WiFiManagerTask.cpp
#include "WiFiManagerTask.h"

WiFiManagerTask::WiFiManagerTask(HardwareInterface* hardware, const char* ssid, const char* password)
    : hardware(hardware), ssid(ssid), password(password), 
      currentState(DISCONNECTED), ip(0,0,0,0), 
      lastCheckTime(0), connectionStartTime(0) {}

void WiFiManagerTask::setup() {
    hardware->println("Initializing WiFi...");
    WiFi.begin(ssid, password);
    currentState = CONNECTING;
    connectionStartTime = hardware->millis();
}

void WiFiManagerTask::loop() {
    unsigned long currentTime = hardware->millis();
    
    switch (currentState) {
        case DISCONNECTED:
            // 可以添加重试逻辑
            break;
            
        case CONNECTING:
            if (WiFi.status() == WL_CONNECTED) {
                currentState = CONNECTED;
                ip = WiFi.localIP();
                hardware->println("\nWiFi connected!");
                hardware->print("IP address: ");
                hardware->println(ip.toString().c_str());
            } 
            else if (currentTime - connectionStartTime > 15000) { // 15秒超时
                currentState = DISCONNECTED;
                hardware->println("\nWiFi connection failed");
            }
            break;
            
        case CONNECTED:
            // 每5秒检查一次连接状态
            if (currentTime - lastCheckTime >= 5000) {
                lastCheckTime = currentTime;
                
                if (WiFi.status() != WL_CONNECTED) {
                    currentState = DISCONNECTED;
                    hardware->println("WiFi disconnected!");
                }
            }
            break;
    }
}

void WiFiManagerTask::onEvent(uint8_t eventId, void* data) {
    // 不需要处理事件
}

bool WiFiManagerTask::isConnected() const {
    return currentState == CONNECTED;
}

IPAddress WiFiManagerTask::getIP() const {
    return ip;
}
