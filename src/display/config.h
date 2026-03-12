#pragma once

// Display hardware configuration
#define LED_PIN 3
#define MATRIX_WIDTH 16
#define MATRIX_HEIGHT 16
#define BRIGHTNESS 205

// Matrix configuration
#define MATRIX_TYPE (NEO_MATRIX_TOP + NEO_MATRIX_RIGHT + NEO_MATRIX_ROWS + NEO_MATRIX_ZIGZAG)
#define PIXEL_TYPE (NEO_GRB + NEO_KHZ800)

// Display text settings
#define TEXT_CURSOR_X 2
#define TEXT_CURSOR_Y 1
#define TEXT_SIZE_W 1
#define TEXT_SIZE_H 2

// Animation settings
#define SCROLL_DELAY 80
#define SCROLL_PAUSE 500