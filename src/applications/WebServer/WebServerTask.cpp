#include "WebServerTask.h"

WebServerTask::WebServerTask(HardwareInterface* hardware, int port)
    : hardware(hardware), server(port), motorControlCallback(nullptr) {}

void WebServerTask::setup() {
    server.begin();
    hardware->println("Web server started on port 80");
}

void WebServerTask::loop() {
    WiFiClient client = server.available();
    
    if (client) {
        hardware->println("New client connected");
        handleClient(client);
        client.stop();
        hardware->println("Client disconnected");
    }
}

void WebServerTask::setMotorControlCallback(void (*callback)(String direction)) {
    motorControlCallback = callback;
}

void WebServerTask::onEvent(uint8_t eventId, void* data) {
    // 不需要处理事件
}

void WebServerTask::handleClient(WiFiClient client) {
    String request = client.readStringUntil('\r');
    client.flush();
    
    hardware->print("Request: ");
    hardware->println(request);
    
    if (request.indexOf("/control") != -1) {
        String direction = "";
        
        // 解析方向参数
        int dirIndex = request.indexOf("direction=");
        if (dirIndex != -1) {
            // 找到参数值开始位置（跳过"direction="）
            int start = dirIndex + 10; // "direction=" 长度是9
            
            // 找到参数值结束位置
            int end = request.indexOf('&', start);
            if (end == -1) end = request.indexOf(' ', start);
            if (end == -1) end = request.indexOf('?', start);
            if (end == -1) end = request.length();
            
            direction = request.substring(start, end);
            direction.trim(); // 移除首尾空白
            
            // 调试信息
            hardware->print("Cleaned direction: [");
            hardware->print(direction);
            hardware->println("]");
            
            // 调用回调函数
            if (motorControlCallback) {
                motorControlCallback(direction);
                
                // 发送响应
                client.println("HTTP/1.1 200 OK");
                client.println("Content-Type: text/html");
                client.println();
                client.println("OK");
            }
        }
    } else {
        sendControlPage(client);
    }
}

void WebServerTask::sendControlPage(WiFiClient client) {
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html; charset=UTF-8"); // 添加字符集声明
    client.println();
    client.println("<!DOCTYPE html>");
    client.println("<html>");
    client.println("<head>");
    client.println("<meta charset=\"UTF-8\">"); // 设置UTF-8编码
    client.println("<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
    client.println("<title>车辆控制</title>");
    client.println("<style>");
    client.println("body {");
    client.println("  font-family: 'Microsoft YaHei', '微软雅黑', sans-serif;"); // 使用中文字体
    client.println("  display: flex;");
    client.println("  flex-direction: column;");
    client.println("  align-items: center;");
    client.println("  justify-content: center;");
    client.println("  min-height: 100vh;");
    client.println("  margin: 0;");
    client.println("  background-color: #f5f5f5;");
    client.println("}");
    client.println(".container {");
    client.println("  text-align: center;");
    client.println("  padding: 20px;");
    client.println("  background-color: white;");
    client.println("  border-radius: 15px;");
    client.println("  box-shadow: 0 4px 8px rgba(0,0,0,0.1);");
    client.println("}");
    client.println("h1 {");
    client.println("  color: #333;");
    client.println("  margin-bottom: 30px;");
    client.println("}");
    client.println(".control-panel {");
    client.println("  display: grid;");
    client.println("  grid-template-columns: repeat(3, 1fr);");
    client.println("  grid-gap: 15px;");
    client.println("  max-width: 400px;");
    client.println("}");
    client.println(".control-btn {");
    client.println("  padding: 20px;");
    client.println("  font-size: 18px;");
    client.println("  font-weight: bold;");
    client.println("  border: none;");
    client.println("  border-radius: 10px;");
    client.println("  cursor: pointer;");
    client.println("  transition: all 0.2s;");
    client.println("  box-shadow: 0 4px 6px rgba(0,0,0,0.1);");
    client.println("}");
    client.println(".control-btn:active {");
    client.println("  transform: translateY(2px);");
    client.println("  box-shadow: 0 2px 4px rgba(0,0,0,0.1);");
    client.println("}");
    client.println(".forward {");
    client.println("  grid-column: 2;");
    client.println("  background-color: #4CAF50;");
    client.println("  color: white;");
    client.println("}");
    client.println(".backward {");
    client.println("  grid-column: 2;");
    client.println("  background-color: #2196F3;");
    client.println("  color: white;");
    client.println("}");
    client.println(".left {");
    client.println("  background-color: #FFC107;");
    client.println("  color: #333;");
    client.println("}");
    client.println(".right {");
    client.println("  background-color: #FFC107;");
    client.println("  color: #333;");
    client.println("}");
    client.println(".stop {");
    client.println("  grid-column: 2;");
    client.println("  background-color: #F44336;");
    client.println("  color: white;");
    client.println("}");
    client.println("</style>");
    client.println("<script>");
    client.println("function sendCommand(direction) {");
    client.println("  fetch('/control?direction=' + direction);");
    client.println("}");
    client.println("</script>");
    client.println("</head>");
    client.println("<body>");
    client.println("<div class=\"container\">");
    client.println("<h1>测试用1：控制小车移动</h1>");
    client.println("<div class=\"control-panel\">");
    client.println("<button class=\"control-btn forward\" onmousedown=\"sendCommand('forward')\" ontouchstart=\"sendCommand('forward')\">前进</button>");
    client.println("<button class=\"control-btn left\" onmousedown=\"sendCommand('left')\" ontouchstart=\"sendCommand('left')\">左转</button>");
    client.println("<button class=\"control-btn stop\" onmousedown=\"sendCommand('stop')\" ontouchstart=\"sendCommand('stop')\">停止</button>");
    client.println("<button class=\"control-btn right\" onmousedown=\"sendCommand('right')\" ontouchstart=\"sendCommand('right')\">右转</button>");
    client.println("<button class=\"control-btn backward\" onmousedown=\"sendCommand('backward')\" ontouchstart=\"sendCommand('backward')\">后退</button>");
    client.println("</div>");
    client.println("</div>");
    client.println("</body>");
    client.println("</html>");
}
