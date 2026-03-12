#pragma once

#include <time.h>

struct TrafficLightState {
    bool forceRed = false;
    time_t redUntilEpochSec = 0;
    int durationRed = 0;
    char redUntilISO[32] = "";
    uint8_t brightness = 50;
    bool hasValidData = false;
};

struct AppState {
    bool wifiConnected = false;
    bool wsConnected = false;
    TrafficLightState trafficLight;
};

extern AppState appState;

// Traffic light state functions
bool parseTrafficLightMessage(const char* jsonMessage);
void printTrafficLightState();
bool isRedActive();
int getSecondsUntilRedEnd();
bool validateAndSetBrightness(uint8_t brightness);
void updateDisplayBrightness();

// Display brightness update callback
typedef void (*BrightnessUpdateCallback)(uint8_t brightness);
void setBrightnessUpdateCallback(BrightnessUpdateCallback callback);
