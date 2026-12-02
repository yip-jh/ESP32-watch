#include "display/display.hpp"
#include "data/geometry.hpp"
#include "fonts/fonts.hpp"

#include "other/config.hpp"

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

void Display::markDirty(Box box) {
    const Origin origin   = box.getOrigin();
    const Dimensions dims = box.getDimensions();

    // Get on-screen area
    const int x1 = std::max(0, origin.x);
    const int y1 = std::max(0, origin.y);
    const int x2 = std::min<int>(config::TFT_WIDTH, origin.x + dims.w);
    const int y2 = std::min<int>(config::TFT_HEIGHT, origin.y + dims.h);

    if (x2 <= x1 || y2 <= y1)
        return;

    // convert to tile indexes
    const int tileX1 = x1 / tileSize;
    const int tileY1 = y1 / tileSize;
    const int tileX2 = (x2 - 1) / tileSize + 1; // inclusive
    const int tileY2 = (y2 - 1) / tileSize + 1; // inclusive

    // Mark bits
    for (int row = tileY1; row < tileY2; ++row)
        for (int col = tileX1; col < tileX2; ++col)
            dirty.set(row * tileColCount + col);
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
    if (!canvas || !canvas->getBuffer()) {
        dirty.reset();
        return;
    }

    uint16_t* framebuffer = canvas->getBuffer();

    // create written flag for conditional endWrite
    bool written = false;

    // for each tile row
    for (int tileRow {0}; tileRow < tileRowCount; ++tileRow) {
        // iterate columns to find runs of consecutive dirty tiles to flush at once
        int tileCol {0};
        while (tileCol < tileColCount) {
            auto tileIsDirty = [&]() {
                return dirty.test(tileRow * tileColCount + tileCol);
            };

            // skip clean tiles until dirty tile found (start of run), break if end of row
            while ((tileCol < tileColCount) && !tileIsDirty())
                ++tileCol;
            if (tileCol == tileColCount)
                break;
            const int startTileCol = tileCol;

            // skip dirty tiles until clean tile or end of row
            while ((tileCol < tileColCount) && tileIsDirty())
                ++tileCol;
            const int endTileCol = tileCol; // exlusive

            // start write
            if (!written)
                st7789.startWrite();

            // set address window using combined origin and dimensions of this run's dirty tiles
            const int x = startTileCol * tileSize;
            const int y = tileRow * tileSize;
            const int w = (endTileCol - startTileCol) * tileSize;
            const int h = tileSize;

            st7789.setAddrWindow(x, y, w, h);

            // push the corresponding real pixels from the framebuffer, row by row
            for (int pixelY {y}; pixelY < y + h; ++pixelY) {
                const int startPixelIndex = pixelY * config::TFT_WIDTH + x;
                st7789.writePixels(framebuffer + startPixelIndex, w);
            }

            written = true;
        }
    }

    if (written) {
        st7789.endWrite();
        written = false;
    }

    // Clear dirty tiles after render
    dirty.reset();
}

// ======== API ========

void Display::setBrightness(uint8_t brightness) {
    analogWrite(config::TFT_BLK, brightness);
}

void Display::fillScreen(uint16_t color) {
    if (!gfx)
        return;
    markDirty(Box {
        Origin {0, 0},
        Dimensions {config::TFT_WIDTH, config::TFT_HEIGHT},
    });
    gfx->fillScreen(color);
}

// ======== SHAPES ========

void Display::drawLine(Point p0, Point p1, Color color) {
    if (!gfx)
        return;
    markDirty(Box {p0, p1});
    gfx->drawLine(p0.x, p0.y, p1.x, p1.y, color);
}

void Display::drawRect(Box box, Color color) {
    if (!gfx)
        return;
    markDirty(box);
    const Origin origin         = box.getOrigin();
    const Dimensions dimensions = box.getDimensions();
    gfx->drawRect(origin.x, origin.y, dimensions.w, dimensions.h, color);
}

void Display::fillRect(Box box, Color color) {
    if (!gfx)
        return;
    markDirty(box);
    const Origin origin         = box.getOrigin();
    const Dimensions dimensions = box.getDimensions();
    gfx->fillRect(origin.x, origin.y, dimensions.w, dimensions.h, color);
}

void Display::drawCircle(Point center, int radius, Color color) {
    if (!gfx || radius < 0)
        return;
    markDirty(Box {
        Position::CENTER,
        center,
        Dimensions {radius * 2 + 1, radius * 2 + 1},
    });
    gfx->drawCircle(center.x, center.y, radius, color);
}

void Display::fillCircle(Point center, int radius, Color color) {
    if (!gfx || radius < 0)
        return;
    markDirty(Box {
        Position::CENTER,
        center,
        Dimensions {radius * 2 + 1, radius * 2 + 1},
    });
    gfx->fillCircle(center.x, center.y, radius, color);
}

// ======== TEXT ========

Dimensions Display::getTextDimensions(const char* text, const uint8_t size) {
    if (!gfx || !text)
        return {0, 0};

    uint8_t backup = size;

    gfx->setTextSize(size);
    Dimensions out = getOffsetAndDimensions(text).second;
    gfx->setTextSize(backup);
    return out;
}

void Display::print(const char* text,
                    const uint8_t size,
                    const Color color,
                    const Position position,
                    const Point point,
                    const TextAlign alignment) {
    if (!gfx)
        return;

    ColoredText coloredText {text, color};
    print(&coloredText, 1, size, position, point, alignment);
}

void Display::print(const ColoredText sections[],
                    const size_t count,
                    const uint8_t size,
                    const Position position,
                    const Point point,
                    const TextAlign alignment) {
    if (!gfx)
        return;

    gfx->setTextSize(size);

    // Merge inside a buffer for analysis and create a string view for later
    constexpr size_t bufferSize = config::MAX_PRINT_TEXT_LENGTH + 1;
    char merged[bufferSize];
    size_t mergedLen {0};

    for (size_t i {0}; i < count; ++i) {
        const ColoredText& section = sections[i];
        if (!section.text)
            continue;

        const size_t len = std::strlen(section.text);
        const size_t n   = std::min(len, bufferSize - 1 - mergedLen);
        std::memcpy(merged + mergedLen, section.text, n);
        mergedLen += n;
    }
    merged[mergedLen] = '\0';
    std::string_view merged_sv {merged};

    // Get overall offset and dimensions
    const auto [offset, dims] = getOffsetAndDimensions(merged);

    // Place the text's bounding box so its `position` point is at `point`
    Box textBox {Point {0, 0}, dims};
    textBox.move(position, point);
    markDirty(textBox);
    const Point cursor = textBox.getOrigin() + offset;
    gfx->setCursor(cursor.x, cursor.y);

    // Gets the aligned x position to draw the line relative to maxWidth
    auto getAlignedX = [&](const int x, std::string_view line, const int maxWidth) {
        // Copy line from string view into a null-terminated buffer
        char lineBuffer[config::MAX_PRINT_LINE_LENGTH + 1] {};
        const size_t copyLen = std::min(line.size(), static_cast<size_t>(config::MAX_PRINT_LINE_LENGTH));
        line.copy(lineBuffer, copyLen);
        lineBuffer[copyLen] = '\0';

        // Return adjusted x position
        const auto lineWidth = getOffsetAndDimensions(lineBuffer).second.w;
        return (alignment == TextAlign::LEFT)     ? x
               : (alignment == TextAlign::CENTER) ? x + (maxWidth - lineWidth) / 2
                                                  : x + (maxWidth - lineWidth);
    };

    // Align the first line before drawing
    const size_t firstLineEnd        = merged_sv.find('\n');
    const std::string_view firstLine = merged_sv.substr(0, firstLineEnd);
    gfx->setCursor(getAlignedX(cursor.x, firstLine, dims.w), gfx->getCursorY());

    // Print each section char by char, handling newlines when encountered
    size_t charsSeen {0}; /// Total chars seen, for looking up the merged string
    for (size_t section_i {0}; section_i < count; ++section_i) {

        const ColoredText& section = sections[section_i];
        if (!section.text)
            continue;

        gfx->setTextColor(section.color);

        // Print char by char
        for (size_t char_i {0};; ++char_i, ++charsSeen) {
            const char c = section.text[char_i];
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
                int alignedX = getAlignedX(cursor.x, line_sv, dims.w);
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
