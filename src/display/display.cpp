#include "display/display.hpp"

#include "config.hpp"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>

#include <string_view>
#include <cstdint>
#include <utility>
#include <algorithm>

// ======== PRIVATE METHODS ========

std::pair<Offset, Dimensions> Display::getOffsetAndDimensions(const char* text) {
    if (!gfx || !text)
        return {{0, 0}, {0, 0}};

    int16_t x, y;
    uint16_t w, h;
    gfx->getTextBounds(text, 0, 0, &x, &y, &w, &h);

    x = static_cast<int16_t>(-x);
    y = static_cast<int16_t>(-y);
    return {{x, y}, {w, h}};
}

Coords Display::getTopLeft(Coords coords, Dimensions dims, Anchor anchor) {
    auto getXOffset = [&]() {
        switch (anchor) {
            case Anchor::TOP_LEFT:
            case Anchor::LEFT:
            case Anchor::BOTTOM_LEFT:  return 0;
            case Anchor::TOP:
            case Anchor::CENTER:
            case Anchor::BOTTOM:       return -dims.w / 2;
            case Anchor::RIGHT:
            case Anchor::TOP_RIGHT:
            case Anchor::BOTTOM_RIGHT: return -dims.w;
        }
        return 0;
    };

    auto getYOffset = [&]() {
        switch (anchor) {
            case Anchor::TOP_LEFT:
            case Anchor::TOP:
            case Anchor::TOP_RIGHT:    return 0;
            case Anchor::LEFT:
            case Anchor::CENTER:
            case Anchor::RIGHT:        return -dims.h / 2;
            case Anchor::BOTTOM_LEFT:
            case Anchor::BOTTOM:
            case Anchor::BOTTOM_RIGHT: return -dims.h;
        }
        return 0;
    };

    return {coords.x + getXOffset(), coords.y + getYOffset()};
}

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

void Display::print(const char* text, //
                    Coords coords,
                    Anchor anchor,
                    Alignment alignment,
                    uint8_t size,
                    uint16_t color) {
    if (!gfx || !text)
        return;

    // Set constant attributes
    gfx->setTextSize(size);
    gfx->setTextColor(color);

    // Get offset and dimensions
    const auto [offset, dims] = getOffsetAndDimensions(text);
    const Coords cursor       = getTopLeft(coords, dims, anchor) + offset;
    gfx->setCursor(cursor.x, cursor.y);

    // Print each line according to alignment
    std::string_view sv {text};
    size_t start {0};
    while (true) {
        const size_t end               = sv.find('\n', start);
        const std::string_view line_sv = sv.substr(start, end - start);

        // Copy line from string view into a null-terminator buffer
        char lineBuffer[config::LINE_MAX_LEN + 1] {};
        const size_t copyLen = std::min(line_sv.size(), static_cast<size_t>(config::LINE_MAX_LEN));
        line_sv.copy(lineBuffer, copyLen);
        lineBuffer[copyLen] = '\0';

        // Adjust the line x position
        const auto lineWidth = getOffsetAndDimensions(lineBuffer).second.w;
        const int alignedX   = (alignment == Alignment::LEFT)     ? cursor.x
                               : (alignment == Alignment::CENTER) ? cursor.x + (dims.w - lineWidth) / 2
                                                                  : cursor.x + (dims.w - lineWidth);

        // Draw the line
        gfx->setCursor(alignedX, gfx->getCursorY());
        gfx->write(reinterpret_cast<const uint8_t*>(line_sv.data()), line_sv.size());

        if (end == std::string_view::npos)
            break;

        // Advance to next line
        gfx->write('\n');
        start = end + 1;
    }
}
