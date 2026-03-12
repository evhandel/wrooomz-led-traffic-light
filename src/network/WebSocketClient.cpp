#include "WebSocketClient.h"
#include "../display/Display.h"
#include "../state/state.h"
#include "time.h"

Display* WebSocketManager::displayInstance = nullptr;
bool WebSocketManager::connected = false;
unsigned long WebSocketManager::lastPingTime = 0;

WebSocketManager::WebSocketManager(Display* display) {
    displayInstance = display;
}

void WebSocketManager::begin() {
    if (WS_USE_SSL) {
        webSocket.beginSSL(WS_HOST, WS_PORT, WS_PATH);
    } else {
        webSocket.begin(WS_HOST, WS_PORT, WS_PATH);
    }
    webSocket.onEvent(onEvent);
    webSocket.setReconnectInterval(WS_RECONNECT_INTERVAL);
}

void WebSocketManager::loop() {
    webSocket.loop();
    checkPingTimeout();
}

void WebSocketManager::sendMessage(const char* message) {
    webSocket.sendTXT(message);
}

bool WebSocketManager::isConnected() {
    return connected;
}

void WebSocketManager::onEvent(WStype_t type, uint8_t * payload, size_t length) {
    switch (type) {
        case WStype_DISCONNECTED:
            Serial.println("[ws] Disconnected");
            connected = false;
            lastPingTime = 0;
            break;
        case WStype_CONNECTED:
            Serial.println("[ws] Connected");
            connected = true;
            lastPingTime = millis();
            if (displayInstance) {
                displayInstance->clearConnectionTimeoutIcon();
            }
            break;
        case WStype_PING:
            Serial.println("[ws] PING received");
            lastPingTime = millis();
            break;
        case WStype_PONG:
            Serial.println("[ws] PONG received");
            break;
        case WStype_TEXT:
            {
                time_t now = time(nullptr);
                struct tm* timeinfo = localtime(&now);
                Serial.printf("[ws] [%02d:%02d:%02d] Message: %s\n",
                    timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec, (char*)payload);

                if (parseTrafficLightMessage((char*)payload)) {
                    printTrafficLightState();
                } else {
                    Serial.println("[ws] Non-state message, skipping");
                }
            }
            break;
        default:
            Serial.printf("[ws] Event: %d\n", type);
            break;
    }
}

void WebSocketManager::checkPingTimeout() {
    if (connected && lastPingTime > 0) {
        unsigned long currentTime = millis();
        // Handle millis() overflow (~50 days)
        unsigned long timeDiff;
        if (currentTime >= lastPingTime) {
            timeDiff = currentTime - lastPingTime;
        } else {
            timeDiff = (ULONG_MAX - lastPingTime) + currentTime + 1;
        }
        
        if (timeDiff > PING_TIMEOUT_MS) {
            Serial.printf("[ws] Ping timeout: %lu ms without ping, reconnecting...\n", timeDiff);
            showTimeoutIcon();
            reconnect();
        }
    }
}

void WebSocketManager::reconnect() {
    Serial.println("[ws] Reconnecting...");
    webSocket.disconnect();
    connected = false;
    lastPingTime = 0;

    delay(1000);
    
    begin();
}

void WebSocketManager::showTimeoutIcon() {
    if (displayInstance) {
        displayInstance->showConnectionTimeoutIcon();
    }
}
