#pragma once

#include <WebSocketsClient.h>
#include "config.h"

// Forward declaration for Display class
class Display;

class WebSocketManager {
public:
    WebSocketManager(Display* display);
    void begin();
    void loop();
    void sendMessage(const char* message);
    bool isConnected();
    void reconnect();
    void checkPingTimeout();
    static void onEvent(WStype_t type, uint8_t * payload, size_t length);
    static void showTimeoutIcon();
    
private:
    WebSocketsClient webSocket;
    static Display* displayInstance;
    static bool connected;
    static unsigned long lastPingTime;
    static const unsigned long PING_TIMEOUT_MS = 12000;
};
