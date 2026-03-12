#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

class Display {
public:
    Display();
    void begin();
    void clear();
    void show();
    void setBrightness(uint8_t brightness);
    
    // Text display methods
    void displayText(const char* text, uint16_t color);
    void displayNumber(int number, uint16_t color);
    void displayFormattedNumber(int number);
    void drawPixelOnError();
    void displayForceRedPattern();
    void matrixBeforeRerender(uint16_t color);
    
    // Animation methods
    void scrollText(const char* message, unsigned long duration_ms);
    
    // Icon drawing methods
    void drawWiFiIcon(int x, int y, uint16_t color);
    void drawWebIcon(int x, int y, uint16_t color);
    void showConnectionTimeoutIcon();
    void clearConnectionTimeoutIcon();
    
    // Pattern drawing methods
    void drawCheckerboardGreen();
    
    // Color methods
    uint16_t getColorRed();
    uint16_t getColorGreen();
    uint16_t getColorBlue();
    uint16_t getColorGray();
    uint16_t getColorBlack();
    
    // Matrix access
    Adafruit_NeoMatrix& getMatrix();

private:
    Adafruit_NeoMatrix matrix;
    uint16_t colorRed;
    uint16_t colorGreen;
    uint16_t colorBlue;
    uint16_t colorGray;
    uint16_t colorBlack;
};
