#include "display/display.hpp"

#include "config.hpp"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>

// ======== PUBLIC METHODS ========

void Display::init() {
    // Init backlight
    pinMode(config::TFT_BLK, OUTPUT);
    analogWrite(config::TFT_BLK, config::TFT_BLK_DEFAULT_LEVEL);

    // Init SPI
    SPI.begin(config::TFT_SCK, -1, config::TFT_MOSI, config::TFT_CS);

    // Init screen
    st7789.init(config::TFT_WIDTH, config::TFT_HEIGHT);
    st7789.setRotation(config::TFT_ROTATION);

    // Clear screen
    st7789.fillScreen(ST77XX_BLACK);
}

// ======== API ========

void Display::setBrightness(uint8_t brightness) {
    analogWrite(config::TFT_BLK, brightness);
};

void Display::fill(uint16_t color) {
    st7789.fillScreen(color);
}

void Display::drawText(
    int x, int y, const char* text, uint8_t size, uint16_t color, bool fill, uint16_t bgColor) {
    if (fill) st7789.setTextColor(color, bgColor);
    else st7789.setTextColor(color);
    st7789.setTextSize(size);
    st7789.setCursor(x, y);
    st7789.print(text);
}