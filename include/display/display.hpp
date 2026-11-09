#pragma once
#include "config.hpp"

#include <Adafruit_ST7789.h>

/// Displays data through API methods.
/// Initialize with an Adafruit_ST7789 instance.
class Display {
private:
    Adafruit_ST7789 st7789;

public:
    Display() : st7789(&SPI, config::TFT_CS, config::TFT_DC, config::TFT_RST) {}

    void init();

    // ======== API ========

    void setBrightness(uint8_t brightness);
    void fill(uint16_t color);

    void drawText(int x,
                  int y,
                  const char* text,
                  uint8_t size,
                  uint16_t color,
                  bool fill        = false,
                  uint16_t bgColor = 0);
};