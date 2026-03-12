#include "state.h"
#include <ArduinoJson.h>
#include <Arduino.h>

AppState appState;

// Brightness update callback
static BrightnessUpdateCallback brightnessCallback = nullptr;

bool parseTrafficLightMessage(const char* jsonMessage) {
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, jsonMessage);

    if (error) {
        Serial.print("[state] JSON parse error: ");
        Serial.println(error.c_str());
        return false;
    }

    if (!doc["type"] || strcmp(doc["type"], "state") != 0) {
        Serial.println("[state] Not a 'state' message, skipping");
        return false;
    }

    JsonObject data = doc["data"];
    if (!data) {
        Serial.println("[state] Missing 'data' section in JSON");
        return false;
    }

    if (data["forceRed"].is<bool>()) {
        appState.trafficLight.forceRed = data["forceRed"];
    }
    
    if (data["redUntilEpochSec"].is<long>()) {
        appState.trafficLight.redUntilEpochSec = data["redUntilEpochSec"];
    }
    
    if (data["durationRed"].is<int>()) {
        appState.trafficLight.durationRed = data["durationRed"];
    }
    
    if (data["brightness"].is<int>()) {
        int newBrightness = data["brightness"];
        if (validateAndSetBrightness(newBrightness)) {
            updateDisplayBrightness();
        }
    }
    
    if (data["redUntil"].is<const char*>()) {
        strncpy(appState.trafficLight.redUntilISO, data["redUntil"], sizeof(appState.trafficLight.redUntilISO) - 1);
        appState.trafficLight.redUntilISO[sizeof(appState.trafficLight.redUntilISO) - 1] = '\0';
    }
    
    appState.trafficLight.hasValidData = true;
    
    Serial.println("[state] Traffic light state updated");
    return true;
}

void printTrafficLightState() {
    if (!appState.trafficLight.hasValidData) {
        Serial.println("[state] No traffic light data available");
        return;
    }

    Serial.println("=== TRAFFIC LIGHT STATE ===");
    Serial.printf("Force red: %s\n", appState.trafficLight.forceRed ? "YES" : "NO");
    Serial.printf("Red duration: %d sec\n", appState.trafficLight.durationRed);
    Serial.printf("Matrix brightness: %d (0-255)\n", appState.trafficLight.brightness);
    Serial.printf("Red until (ISO): %s\n", appState.trafficLight.redUntilISO);
    Serial.printf("Red until (epoch): %lld\n", appState.trafficLight.redUntilEpochSec);

    time_t now = time(nullptr);
    Serial.printf("Current time (epoch): %lld\n", now);

    if (isRedActive()) {
        int secondsLeft = getSecondsUntilRedEnd();
        Serial.printf("[state] RED ACTIVE, %d sec remaining\n", secondsLeft);
    } else {
        Serial.println("[state] Red inactive");
    }
    Serial.println("===========================");
}

bool isRedActive() {
    if (!appState.trafficLight.hasValidData) {
        return false;
    }

    time_t now = time(nullptr);
    return (now < appState.trafficLight.redUntilEpochSec) || appState.trafficLight.forceRed;
}

int getSecondsUntilRedEnd() {
    if (!appState.trafficLight.hasValidData) {
        return 0;
    }
    
    if (appState.trafficLight.forceRed) {
        return -1; // indefinite, force red mode
    }
    
    time_t now = time(nullptr);
    int secondsLeft = appState.trafficLight.redUntilEpochSec - now;
    return secondsLeft > 0 ? secondsLeft : 0;
}

bool validateAndSetBrightness(uint8_t brightness) {
    if (brightness > 255) {
        Serial.printf("[state] Brightness %d exceeds max, clamping to 255\n", brightness);
        appState.trafficLight.brightness = 255;
        return true;
    }

    if (brightness < 1 && brightness != 0) {
        Serial.printf("[state] Brightness %d too low, setting to 1\n", brightness);
        appState.trafficLight.brightness = 1;
        return true;
    }

    uint8_t oldBrightness = appState.trafficLight.brightness;
    appState.trafficLight.brightness = brightness;

    if (oldBrightness != brightness) {
        Serial.printf("[state] Brightness changed: %d -> %d\n", oldBrightness, brightness);
        return true;
    }

    return false;
}

void updateDisplayBrightness() {
    Serial.printf("[display] Updating matrix brightness: %d\n", appState.trafficLight.brightness);

    if (brightnessCallback != nullptr) {
        brightnessCallback(appState.trafficLight.brightness);
    } else {
        Serial.println("[display] Brightness callback not set");
    }
}

void setBrightnessUpdateCallback(BrightnessUpdateCallback callback) {
    brightnessCallback = callback;
    Serial.println("[state] Brightness callback registered");
}