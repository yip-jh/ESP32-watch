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
    SPI.begin(config::TFT_SCL, -1, config::TFT_SDA, config::TFT_CS);

    // Init screen
    st7789.init(config::TFT_WIDTH, config::TFT_HEIGHT);
    st7789.setRotation(config::TFT_ROTATION);

    // Init framebuffer
    canvas = new GFXcanvas16(config::TFT_WIDTH, config::TFT_HEIGHT);
    if (canvas && canvas->getBuffer())
        gfx = canvas;
    else
        gfx = &st7789;

    // GFX settings
    gfx->setTextWrap(false);
}

void Display::render() {
    if (canvas && canvas->getBuffer())
        st7789.drawRGBBitmap(0, 0, canvas->getBuffer(), config::TFT_WIDTH, config::TFT_HEIGHT);
}

// ======== API ========

void Display::setBrightness(uint8_t brightness) {
    analogWrite(config::TFT_BLK, brightness);
};

void Display::fillScreen(uint16_t color) {
    if (!gfx)
        return;
    gfx->fillScreen(color);
}

void Display::drawText(int x, int y, const char* text, uint8_t size, uint16_t color) {
    if (!gfx || !text)
        return;
    gfx->setTextColor(color);
    gfx->setTextSize(size);
    gfx->setCursor(x, y);

    size_t start {0};
    size_t end {0};
    while (true) {
        char c = text[end];
        if (c == '\n' || c == '\0') {
            // Write if there is content
            if (end > start) {
                // Adjust cursor x; Adafruit GFX library sets it to 0 after newline
                gfx->setCursor(x, gfx->getCursorY());
                gfx->write(reinterpret_cast<const uint8_t*>(text + start), end - start);
            }

            // If null terminator, finish
            if (c == '\0')
                break;

            // Else start next line
            gfx->write('\n');
            start = end + 1;
        }
        ++end;
    }
}