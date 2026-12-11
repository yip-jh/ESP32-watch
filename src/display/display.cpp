#include "display/display.hpp"

#include "other/config.hpp"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>
#include <Arduino.h>
#include "driver/gpio.h"

void Display::init() {
    // Deep sleep holds backlight pin low, disable hold to regain control of the pin
    gpio_hold_dis(static_cast<gpio_num_t>(config::TFT_BLK));

    // Init backlight
    pinMode(config::TFT_BLK, OUTPUT);
    setBrightness(config::TFT_BLK_DEFAULT_LEVEL);

    // Init SPI
    SPI.begin(config::TFT_SCL, -1, config::TFT_SDA, config::TFT_CS);

    // Init screen
    st7789.init(config::TFT_WIDTH, config::TFT_HEIGHT);
    st7789.setRotation(config::TFT_ROTATION);

    // Init framebuffer (falls back to direct TFT writes if allocation fails)
    framebuffer.init(&st7789);
}

void Display::setBrightness(uint8_t brightness) {
    this->brightness = brightness;
    analogWrite(config::TFT_BLK, brightness);
}

uint8_t Display::getBrightness() const {
    return brightness;
}

void Display::render() {
    GFXcanvas16* canvas = framebuffer.canvas;
    if (!canvas || !canvas->getBuffer()) {
        framebuffer.dirtyTiles.reset();
        return;
    }

    uint16_t* framebufferBuffer = canvas->getBuffer();

    // create written flag for conditional endWrite
    bool written = false;

    // for each tile row
    for (int tileRow {0}; tileRow < Framebuffer::tileRowCount; ++tileRow) {
        // iterate columns to find runs of consecutive dirty tiles to flush at once
        int tileCol {0};
        while (tileCol < Framebuffer::tileColCount) {
            auto tileIsDirty = [&]() {
                return framebuffer.dirtyTiles.test(tileRow * Framebuffer::tileColCount + tileCol);
            };

            // skip clean tiles until dirty tile found (start of run), break if end of row
            while ((tileCol < Framebuffer::tileColCount) && !tileIsDirty())
                ++tileCol;
            if (tileCol == Framebuffer::tileColCount)
                break;
            const int startTileCol = tileCol;

            // skip dirty tiles until clean tile or end of row
            while ((tileCol < Framebuffer::tileColCount) && tileIsDirty())
                ++tileCol;
            const int endTileCol = tileCol; // exlusive

            // start write
            if (!written)
                st7789.startWrite();

            // set address window using combined origin and dimensions of this run's dirty tiles
            const int x = startTileCol * Framebuffer::tileSize;
            const int y = tileRow * Framebuffer::tileSize;
            const int w = (endTileCol - startTileCol) * Framebuffer::tileSize;
            const int h = Framebuffer::tileSize;

            st7789.setAddrWindow(x, y, w, h);

            // push the corresponding real pixels from the framebuffer, row by row
            for (int pixelY {y}; pixelY < y + h; ++pixelY) {
                const int startPixelIndex = pixelY * config::TFT_WIDTH + x;
                st7789.writePixels(framebufferBuffer + startPixelIndex, w);
            }

            written = true;
        }
    }

    if (written) {
        st7789.endWrite();
        written = false;
    }

    // Clear dirty tiles after render
    framebuffer.dirtyTiles.reset();
}
