#include "Display.h"

Display::Display() : matrix(Adafruit_NeoMatrix(
    MATRIX_WIDTH, MATRIX_HEIGHT, LED_PIN,
    MATRIX_TYPE,
    PIXEL_TYPE
)) {
    // Initialize colors
    colorRed = matrix.Color(255, 0, 0);
    colorGreen = matrix.Color(0, 255, 0);
    colorBlue = matrix.Color(0, 0, 255);
    colorGray = matrix.Color(128, 128, 128);
    colorBlack = matrix.Color(0, 0, 0);
}

void Display::begin() {
    matrix.begin();
    matrix.setTextWrap(false);
    matrix.setBrightness(BRIGHTNESS);
    matrix.fillScreen(0);
}

void Display::clear() {
    matrix.clear();
}

void Display::show() {
    matrix.show();
}

void Display::setBrightness(uint8_t brightness) {
    matrix.setBrightness(brightness);
}

void Display::displayText(const char* text, uint16_t color) {
    matrix.setCursor(TEXT_CURSOR_X, TEXT_CURSOR_Y);
    matrix.setTextColor(color);
    matrix.setTextSize(TEXT_SIZE_W, TEXT_SIZE_H);
    matrix.print(text);
}

void Display::displayNumber(int number, uint16_t color) {
    matrix.setCursor(TEXT_CURSOR_X, TEXT_CURSOR_Y);
    matrix.setTextColor(color);
    matrix.setTextSize(TEXT_SIZE_W, TEXT_SIZE_H);
    matrix.print(number);
}

void Display::displayFormattedNumber(int number) {
    // Clamp to 99
    if (number > 99) {
        number = 99;
    }
    
    matrix.clear();
    
    // Green checkerboard pattern for 0 (power-saving)
    if (number == 0) {
        drawCheckerboardGreen();
        matrix.show();
        return;
    }
    
    matrix.setCursor(TEXT_CURSOR_X, TEXT_CURSOR_Y);
    matrix.setTextColor(colorRed);
    matrix.setTextSize(TEXT_SIZE_W, TEXT_SIZE_H);

    // Replace digit 0 with letter O for better readability on LED matrix
    if (number < 10) {
        matrix.print("O");
        matrix.setCursor(TEXT_CURSOR_X - 1, TEXT_CURSOR_Y); // shift on the left 1px to make font bolder
        matrix.print("O");

        matrix.setCursor(TEXT_CURSOR_X + 8, TEXT_CURSOR_Y);
        matrix.print(number);
        matrix.setCursor(TEXT_CURSOR_X + 8 - 1, TEXT_CURSOR_Y); // shift on the left 1px to make font bolder
        matrix.print(number);
    } else {
        int tens = number / 10;
        int ones = number % 10;
        if (tens == 0) {
            matrix.print("O");
            matrix.setCursor(TEXT_CURSOR_X - 1, TEXT_CURSOR_Y); // shift on the left 1px to make font bolder
            matrix.print("O");
        } else {
            matrix.print(tens);
            matrix.setCursor(TEXT_CURSOR_X - 1, TEXT_CURSOR_Y); // shift on the left 1px to make font bolder
            matrix.print(tens);
        }
        
        matrix.setCursor(TEXT_CURSOR_X + 8, TEXT_CURSOR_Y);
        if (ones == 0) {
            matrix.print("O");
            matrix.setCursor(TEXT_CURSOR_X + 8 - 1, TEXT_CURSOR_Y); // shift on the left 1px to make font bolder
            matrix.print("O");
        } else {
            matrix.print(ones);
            matrix.setCursor(TEXT_CURSOR_X + 8 - 1, TEXT_CURSOR_Y); // shift on the left 1px to make font bolder
            matrix.print(ones);
        }
    }
    
    matrix.show();
}

void Display::displayForceRedPattern() {
    matrix.clear();
    
    // Border rectangle
    for (int x = 0; x < MATRIX_WIDTH; x++) {
        matrix.drawPixel(x, 0, colorRed);
        matrix.drawPixel(x, MATRIX_HEIGHT - 1, colorRed);
    }
    for (int y = 0; y < MATRIX_HEIGHT; y++) {
        matrix.drawPixel(0, y, colorRed);
        matrix.drawPixel(MATRIX_WIDTH - 1, y, colorRed);
    }

    // Diagonal cross (X pattern)
    for (int i = 0; i < MATRIX_WIDTH; i++) {
        matrix.drawPixel(i, i, colorRed);
        matrix.drawPixel(i, i + 1, colorRed);
        matrix.drawPixel(i, i - 1, colorRed);
        // Anti-diagonal
        matrix.drawPixel(i, MATRIX_HEIGHT - 1 - i, colorRed);
        matrix.drawPixel(i, MATRIX_HEIGHT - 2 - i, colorRed);
        matrix.drawPixel(i, MATRIX_HEIGHT - i, colorRed);
    
    }
    
    matrix.show();
}

void Display::matrixBeforeRerender(uint16_t color) {
    matrix.clear();
    matrix.setCursor(TEXT_CURSOR_X, TEXT_CURSOR_Y);
    matrix.setTextColor(color);
    matrix.setTextSize(TEXT_SIZE_W, TEXT_SIZE_H);
}

void Display::scrollText(const char* message, unsigned long duration_ms) {
    int16_t x1, y1;
    uint16_t w, h;
    matrix.getTextBounds(message, 0, 0, &x1, &y1, &w, &h);
    int textWidth = w;

    int x = 0;
    unsigned long start = millis();

    while (millis() - start < duration_ms) {
        matrix.fillScreen(0);
        matrix.setCursor(x, 5);
        matrix.print(message);
        matrix.show();

        if (x == 0) {
            delay(SCROLL_PAUSE);
        }

        x--;

        if (x < -textWidth) {
            x = matrix.width();
        }

        delay(SCROLL_DELAY);
    }
}

void Display::drawPixelOnError() {
    matrix.drawPixel(1, 1, colorBlue);
    matrix.show();
}

void Display::drawWiFiIcon(int x, int y, uint16_t color) {
    // Center dot (access point)
    matrix.drawPixel(x+7, y+14, color);
    matrix.drawPixel(x+8, y+14, color);
    matrix.drawPixel(x+7, y+13, color);
    matrix.drawPixel(x+8, y+13, color);
    
    // Inner arc
    matrix.drawPixel(x+5, y+12, color);
    matrix.drawPixel(x+5, y+11, color);
    matrix.drawPixel(x+6, y+11, color);
    matrix.drawPixel(x+6, y+10, color);
    matrix.drawPixel(x+7, y+11, color);
    matrix.drawPixel(x+7, y+10, color);
    matrix.drawPixel(x+8, y+11, color);
    matrix.drawPixel(x+8, y+10, color);
    matrix.drawPixel(x+9, y+11, color);
    matrix.drawPixel(x+9, y+10, color);
    matrix.drawPixel(x+10, y+11, color);
    matrix.drawPixel(x+10, y+12, color);
    
    // Middle arc
    matrix.drawPixel(x+3, y+9, color);
    matrix.drawPixel(x+3, y+8, color);
    matrix.drawPixel(x+4, y+8, color);
    matrix.drawPixel(x+4, y+7, color);
    matrix.drawPixel(x+5, y+7, color);
    matrix.drawPixel(x+5, y+6, color);
    matrix.drawPixel(x+6, y+7, color);
    matrix.drawPixel(x+6, y+6, color);
    matrix.drawPixel(x+7, y+7, color);
    matrix.drawPixel(x+7, y+6, color);
    matrix.drawPixel(x+8, y+7, color);
    matrix.drawPixel(x+8, y+6, color);
    matrix.drawPixel(x+9, y+7, color);
    matrix.drawPixel(x+9, y+6, color);
    matrix.drawPixel(x+10, y+7, color);
    matrix.drawPixel(x+10, y+6, color);
    matrix.drawPixel(x+11, y+7, color);
    matrix.drawPixel(x+11, y+8, color);
    matrix.drawPixel(x+12, y+8, color);
    matrix.drawPixel(x+12, y+9, color);
    
    // Outer arc
    matrix.drawPixel(x+1, y+6, color);
    matrix.drawPixel(x+1, y+5, color);
    matrix.drawPixel(x+2, y+5, color);
    matrix.drawPixel(x+2, y+4, color);
    matrix.drawPixel(x+3, y+5, color);
    matrix.drawPixel(x+3, y+4, color);
    matrix.drawPixel(x+4, y+4, color);
    matrix.drawPixel(x+4, y+3, color);
    matrix.drawPixel(x+5, y+4, color);
    matrix.drawPixel(x+5, y+3, color);
    matrix.drawPixel(x+6, y+3, color);
    matrix.drawPixel(x+6, y+2, color);
    matrix.drawPixel(x+7, y+3, color);
    matrix.drawPixel(x+7, y+2, color);
    matrix.drawPixel(x+8, y+3, color);
    matrix.drawPixel(x+8, y+2, color);
    matrix.drawPixel(x+9, y+3, color);
    matrix.drawPixel(x+9, y+2, color);
    matrix.drawPixel(x+10, y+4, color);
    matrix.drawPixel(x+10, y+3, color);
    matrix.drawPixel(x+11, y+4, color);
    matrix.drawPixel(x+11, y+3, color);
    matrix.drawPixel(x+12, y+5, color);
    matrix.drawPixel(x+12, y+4, color);
    matrix.drawPixel(x+13, y+5, color);
    matrix.drawPixel(x+13, y+4, color);
    matrix.drawPixel(x+14, y+6, color);
    matrix.drawPixel(x+14, y+5, color);

}

void Display::drawWebIcon(int x, int y, uint16_t color) {
    // Globe icon with grid lines
    matrix.drawCircle(8, 8, 7, color);
    
    // Equator
    for (int i = 2; i <= 13; i++) {
        matrix.drawPixel(i, 8, color);
    }
    
    // Latitude lines
    for (int i = 4; i <= 11; i++) {
        matrix.drawPixel(i, 5, color);
        matrix.drawPixel(i, 11, color);
    }

    // Central meridian
    for (int i = 2; i <= 13; i++) {
        matrix.drawPixel(8, i, color);
    }
    
    // Left meridian arc
    matrix.drawPixel(5, 3, color);
    matrix.drawPixel(4, 4, color);
    matrix.drawPixel(3, 6, color);
    matrix.drawPixel(3, 7, color);
    matrix.drawPixel(3, 9, color);
    matrix.drawPixel(3, 10, color);
    matrix.drawPixel(4, 12, color);
    matrix.drawPixel(5, 13, color);
    
    // Right meridian arc
    matrix.drawPixel(11, 3, color);
    matrix.drawPixel(12, 4, color);
    matrix.drawPixel(13, 6, color);
    matrix.drawPixel(13, 7, color);
    matrix.drawPixel(13, 9, color);
    matrix.drawPixel(13, 10, color);
    matrix.drawPixel(12, 12, color);
    matrix.drawPixel(11, 13, color);
    
    // Corner detail pixels
    matrix.drawPixel(6, 2, color);
    matrix.drawPixel(10, 2, color);
    matrix.drawPixel(6, 14, color);
    matrix.drawPixel(10, 14, color);
}

void Display::showConnectionTimeoutIcon() {
    // Show gray globe icon to indicate connection timeout
    matrix.clear();
    drawWebIcon(0, 0, colorGray);
    matrix.show();
}

void Display::clearConnectionTimeoutIcon() {
    // Clear timeout icon from the matrix
    matrix.clear();
    matrix.show();
}

void Display::drawCheckerboardGreen() {
    // Checkerboard green pattern: every other pixel lit to save power
    for (int y = 0; y < MATRIX_HEIGHT; y++) {
        for (int x = 0; x < MATRIX_WIDTH; x++) {
            if ((x + y) % 2 == 0) {
                matrix.drawPixel(x, y, colorGreen);
            }
        }
    }
}

uint16_t Display::getColorRed() {
    return colorRed;
}

uint16_t Display::getColorGreen() {
    return colorGreen;
}

uint16_t Display::getColorBlue() {
    return colorBlue;
}

uint16_t Display::getColorGray() {
    return colorGray;
}

uint16_t Display::getColorBlack() {
    return colorBlack;
}

Adafruit_NeoMatrix& Display::getMatrix() {
    return matrix;
}
