#pragma once
#include "config.hpp"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>

/// Displays data through API methods.
/// Initialize with an Adafruit_ST7789 instance.
class Display {
private:
    Adafruit_ST7789 st7789;
    GFXcanvas16* canvas {nullptr}; ///< Framebuffer
    Adafruit_GFX* gfx {nullptr};   ///< Runtime draw target: canvas if allocation succeeds, else st7789 directly

public:
    Display() : st7789(&SPI, config::TFT_CS, config::TFT_DC, config::TFT_RES) {}
    ~Display() {
        delete canvas;
    }

    void init();   /// Init backlight, SPI, screen and rotation, and try framebuffer allocation. Must call before API methods
    void render(); /// Render the framebuffer. If framebuffer allocation fails, graphics are drawn directly and this does nothing

    // ======== API ========

    void setBrightness(uint8_t brightness); ///< Set backlight brightness

    void fill(uint16_t color);

    void drawText(int x, int y, const char* text, uint8_t size, uint16_t color, bool fill = false, uint16_t bgColor = 0);
};