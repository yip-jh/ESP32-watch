#pragma once
#include "display/framebuffer.hpp"
#include "other/config.hpp"

#include <Adafruit_ST7789.h>
class Display {
private:
    Adafruit_ST7789 st7789;
    Framebuffer framebuffer;
    uint8_t brightness {config::TFT_BLK_DEFAULT_LEVEL};

public:
    Display() : st7789(&SPI, config::TFT_CS, config::TFT_DC, config::TFT_RES) {}

    /// Init backlight, SPI, screen and rotation, and framebuffer.
    /// Must call before Framebuffer methods.
    void init();

    /// Flush dirty tiles to the TFT and clear dirty tiles.
    /// If framebuffer allocation fails, graphics are drawn directly
    /// by framebuffer and this only clears the dirty set.
    void render();

    /// Sets the backlight brightness.
    void setBrightness(uint8_t brightness);

    /// Gets the backlight brightness.
    uint8_t getBrightness() const;

    Framebuffer& getFramebuffer() { return framebuffer; }
};
