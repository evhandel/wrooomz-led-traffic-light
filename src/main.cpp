#include <Arduino.h>
#include "display/Display.h"
#include "network/WiFiManager.h"
#include "network/WebSocketClient.h"
#include "state/state.h"

// Global objects
Display display;
WiFiManager wifiManager;
WebSocketManager webSocketManager(&display);

unsigned long lastStateOutput = 0;
const unsigned long STATE_OUTPUT_INTERVAL = 100; // ms

unsigned long lastConnectionCheck = 0;
const unsigned long CONNECTION_CHECK_INTERVAL = 1000; // ms

bool lastWiFiConnected = false;
bool lastWebSocketConnected = false;

void onBrightnessUpdate(uint8_t brightness) {
    display.setBrightness(brightness);
    display.show();
    Serial.printf("[display] Brightness updated: %d\n", brightness);
}

void checkAndDisplayConnectionStatus() {
    bool wifiConnected = wifiManager.isConnected();
    bool wsConnected = webSocketManager.isConnected();
    
    if (wifiConnected != lastWiFiConnected || wsConnected != lastWebSocketConnected) {
        if (!wifiConnected) {
            Serial.println("[net] WiFi disconnected");
            display.clear();
            display.drawWiFiIcon(0, 0, display.getColorGray());
            display.show();
        } else if (wifiConnected && !wsConnected) {
            Serial.println("[net] WebSocket disconnected");
            display.clear();
            display.drawWebIcon(0, 0, display.getColorGray());
            display.show();
        } else if (wifiConnected && wsConnected) {
            Serial.println("[net] All connections restored");
            display.clear();
        }

        lastWiFiConnected = wifiConnected;
        lastWebSocketConnected = wsConnected;
    }
}

void setup() {
    Serial.begin(115200);
    Serial.print("hello world");
    
    setBrightnessUpdateCallback(onBrightnessUpdate);

    display.begin();
    display.clear();
    display.setBrightness(appState.trafficLight.brightness);

    // Startup blink animation
    for (int i = 0; i < 4; i++) {
        display.clear();
        if (i % 2 == 0) {
            display.getMatrix().drawPixel(8, 8, display.getColorGray());
        }
        display.show();
        delay(200);
    }
    
    display.clear();
    display.drawWiFiIcon(0, 0, display.getColorGray());
    display.show();
    
    Serial.println("Connecting to WiFi...");
    while (!wifiManager.connect()) {
        delay(200);
    }

    // Show blue WiFi icon on successful connection
    display.clear();
    display.drawWiFiIcon(0, 0, display.getColorBlue());
    display.show();
    delay(1000);

    wifiManager.syncTime();

    display.clear();
    display.drawWebIcon(0, 0, display.getColorGray());
    display.show();

    webSocketManager.begin();

    lastWiFiConnected = wifiManager.isConnected();
    lastWebSocketConnected = webSocketManager.isConnected();
}

void loop() {
    webSocketManager.loop();
    
    unsigned long now = millis();
    
    if (now - lastConnectionCheck >= CONNECTION_CHECK_INTERVAL) {
        lastConnectionCheck = now;
        checkAndDisplayConnectionStatus();
    }
    
    if (now - lastStateOutput >= STATE_OUTPUT_INTERVAL) {
        lastStateOutput = now;

        if (wifiManager.isConnected() && webSocketManager.isConnected() && appState.trafficLight.hasValidData) {
            if (isRedActive()) {
                int secondsLeft = getSecondsUntilRedEnd();
                if (secondsLeft == -1) {
                    display.displayForceRedPattern();
                } else {
                    display.displayFormattedNumber(secondsLeft);
                }
            } else {
                display.displayFormattedNumber(0);
            }
        } else {
          display.clear();
          if (wifiManager.isConnected() && !webSocketManager.isConnected()) {
              display.drawWebIcon(0, 0, display.getColorGray());
          } else if (!wifiManager.isConnected()) {
              display.drawWiFiIcon(0, 0, display.getColorGray());
          }
          display.show();
        }
    }
}