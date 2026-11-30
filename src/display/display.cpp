#include "display/display.hpp"
#include "display/xywh.hpp"
#include "display/anchor.hpp"
#include "display/fonts.hpp"

#include "config.hpp"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>
#include <Arduino.h>

#include <cstdint>
#include <cstddef>
#include <cstring>
#include <utility>
#include <string_view>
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
}

void Display::fillScreen(uint16_t color) {
    if (!gfx)
        return;
    gfx->fillScreen(color);
}

// ======== SHAPES ========

void Display::drawLine(Point p0, Point p1, Color color) {
    if (!gfx)
        return;
    gfx->drawLine(p0.x, p0.y, p1.x, p1.y, color);
}

void Display::drawRect(BoundingBox box, Color color) {
    if (!gfx)
        return;
    gfx->drawRect(box.origin.x, box.origin.y, box.dimensions.w, box.dimensions.h, color);
}

void Display::fillRect(BoundingBox box, Color color) {
    if (!gfx)
        return;
    gfx->fillRect(box.origin.x, box.origin.y, box.dimensions.w, box.dimensions.h, color);
}

void Display::drawCircle(Point center, int radius, Color color) {
    if (!gfx || radius < 0)
        return;
    gfx->drawCircle(center.x, center.y, radius, color);
}

void Display::fillCircle(Point center, int radius, Color color) {
    if (!gfx || radius < 0)
        return;
    gfx->fillCircle(center.x, center.y, radius, color);
}

// ======== TEXT ========

void Display::print(const char* text, //
                    const Anchor anchor,
                    const Alignment alignment,
                    const uint8_t size,
                    const Color color) {
    TextChunk textChunk {text, color};
    print(&textChunk, 1, anchor, alignment, size);
}

void Display::print(const TextChunk* textChunks,
                    const size_t chunkCount,
                    const Anchor anchor,
                    const Alignment alignment,
                    const uint8_t size) {
    if (!gfx)
        return;

    // Set size (constant)
    gfx->setTextSize(size);

    // Merge inside a buffer for analysis and create a string view for later
    constexpr size_t bufferSize = config::MAX_PRINT_TEXT_LENGTH + 1;
    char merged[bufferSize];
    size_t mergedLen {0};

    for (size_t i {0}; i < chunkCount; ++i) {
        const TextChunk& chunk = textChunks[i];
        if (!chunk.text)
            continue;

        const size_t len = std::strlen(chunk.text);
        const size_t n   = std::min(len, bufferSize - 1 - mergedLen);
        std::memcpy(merged + mergedLen, chunk.text, n);
        mergedLen += n;
    }
    merged[mergedLen] = '\0';
    std::string_view merged_sv {merged};

    // Get overall offset and dimensions
    const auto [offset, dims] = getOffsetAndDimensions(merged);
    const Point origin        = Anchor::getOrigin(anchor, dims) + offset;
    gfx->setCursor(origin.x, origin.y);

    // Gets the aligned x position to draw the line relative to maxWidth
    auto getAlignedX = [&](const int x, std::string_view line, const int maxWidth) {
        // Copy line from string view into a null-terminated buffer
        char lineBuffer[config::MAX_PRINT_LINE_LENGTH + 1] {};
        const size_t copyLen = std::min(line.size(), static_cast<size_t>(config::MAX_PRINT_LINE_LENGTH));
        line.copy(lineBuffer, copyLen);
        lineBuffer[copyLen] = '\0';

        // Return adjusted x position
        const auto lineWidth = getOffsetAndDimensions(lineBuffer).second.w;
        return (alignment == Alignment::LEFT)     ? x
               : (alignment == Alignment::CENTER) ? x + (maxWidth - lineWidth) / 2
                                                  : x + (maxWidth - lineWidth);
    };

    // Align the first line before drawing
    const size_t firstLineEnd        = merged_sv.find('\n');
    const std::string_view firstLine = merged_sv.substr(0, firstLineEnd);
    gfx->setCursor(getAlignedX(origin.x, firstLine, dims.w), gfx->getCursorY());

    // Print each chunk char by char, handling newlines when encountered
    size_t charsSeen {0}; /// Total chars seen, for looking up the merged string
    for (size_t chunk_i {0}; chunk_i < chunkCount; ++chunk_i) {

        const TextChunk& chunk = textChunks[chunk_i];
        if (!chunk.text)
            continue;

        gfx->setTextColor(chunk.color);

        // Print char by char
        for (size_t char_i {0};; ++char_i, ++charsSeen) {
            const char c = chunk.text[char_i];
            if (c == '\0')
                break;
            else if (c == '\n') {
                gfx->write('\n');

                // Get the corresponding line in the merged string
                const size_t lineStart {charsSeen + 1};
                if (lineStart > merged_sv.size())
                    break;

                const size_t lineEnd = merged_sv.find('\n', lineStart);
                const size_t lineLen = lineEnd == std::string_view::npos ? std::string_view::npos : lineEnd - lineStart;
                const std::string_view line_sv = merged_sv.substr(lineStart, lineLen);

                // Align x for the new line
                int alignedX = getAlignedX(origin.x, line_sv, dims.w);
                gfx->setCursor(alignedX, gfx->getCursorY());
            } else
                // Print char
                gfx->write(static_cast<uint8_t>(c));
        }
    }
}

void Display::setFont(const GFXfont* font) {
    if (!gfx)
        return;
    gfx->setFont(font);
}

void Display::setFont(const FontFamily& font, bool bold, bool italic) {
    if (bold && italic)
        setFont(font.boldItalic);
    else if (bold)
        setFont(font.bold);
    else if (italic)
        setFont(font.italic);
    else
        setFont(font.normal);
}