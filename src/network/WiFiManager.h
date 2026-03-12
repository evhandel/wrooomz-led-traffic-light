#pragma once

#include <ESP8266WiFi.h>
#include "config.h"

class WiFiManager {
public:
    WiFiManager();
    bool connect();
    bool isConnected();
    IPAddress getLocalIP();
    void syncTime();

private:
    bool timeSync;
};
