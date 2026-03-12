#include "WiFiManager.h"
#include "time.h"

WiFiManager::WiFiManager() : timeSync(false) {
}

bool WiFiManager::connect() {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print("connecting...");
    }
    
    Serial.println();
    Serial.println("[wifi] Connected");
    Serial.print("[wifi] IP: ");
    Serial.println(WiFi.localIP());
    
    return true;
}

bool WiFiManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

IPAddress WiFiManager::getLocalIP() {
    return WiFi.localIP();
}

void WiFiManager::syncTime() {
    // Sync time via NTP
    configTime(0, 0, NTP_SERVER1, NTP_SERVER2);
    Serial.println("Waiting for NTP time sync...");
    time_t now = time(nullptr);
    while (now < 100000) {
        delay(500);
        now = time(nullptr);
        Serial.print(".");
    }
    Serial.printf("\nTime synced: %s\n", ctime(&now));
    timeSync = true;
}
