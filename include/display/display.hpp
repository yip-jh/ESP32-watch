#pragma once
#include "config.hpp"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>

#include <cstdint>
#include <utility>
#include <string_view>

struct XY {
    int x;
    int y;

    XY operator+(const XY& other) {
        return {x + other.x, y + other.y};
    }

    XY operator-(const XY& other) {
        return {x - other.x, y - other.y};
    }

    XY& operator+=(const XY& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    XY& operator-=(const XY& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    bool operator==(const XY& other) {
        return (x == other.x && y == other.y);
    }
};

struct WH {
    int w;
    int h;
};

using Offset     = XY;
using Coords     = XY;
using Dimensions = WH;

/// Defines a reference coordinate's position relative to the bounds of an object to be drawn
enum class Anchor {
    TOP_LEFT,
    TOP,
    TOP_RIGHT,
    LEFT,
    CENTER,
    RIGHT,
    BOTTOM_LEFT,
    BOTTOM,
    BOTTOM_RIGHT,
};

/// Multi-line text alignment
enum class Alignment {
    LEFT,
    CENTER,
    RIGHT,
};

/// Displays data through API methods.
/// Initialize with an Adafruit_ST7789 instance.
class Display {
private:
    Adafruit_ST7789 st7789;
    GFXcanvas16* canvas {nullptr}; ///< Framebuffer
    Adafruit_GFX* gfx {nullptr};   ///< Runtime draw target: canvas if allocation succeeds, else st7789 directly

    /// Get dimensions of text drawn at the current font and size
    /// and the offset required when drawing custom fonts.
    /// The offset should be ADDED to the cursor.
    std::pair<Offset, Dimensions> getOffsetAndDimensions(const char* text);

    /// Get the top-left coordinate of an object with the specified dimensions
    /// with coords as the desired anchor point.
    Coords getTopLeft(Coords coords, Dimensions dims, Anchor anchor);

public:
    Display() : st7789(&SPI, config::TFT_CS, config::TFT_DC, config::TFT_RES) {}
    ~Display() {
        delete canvas;
    }

    /// Init backlight, SPI, screen and rotation, try framebuffer allocation. Must call before API methods
    void init();

    /// Render the framebuffer. If framebuffer allocation fails, graphics are drawn directly and this does nothing
    void render();

    // ======== API ========

    void setBrightness(uint8_t brightness); ///< Set backlight brightness

    void fillScreen(uint16_t color);

    /// Print text with (x,y) as a specified anchor point for the text bounding box.
    /// Multiple lines are aligned using the specified alignment.
    void print(const char* text, //
               Coords coords,
               Anchor anchor,
               Alignment alignment,
               uint8_t size,
               uint16_t color);
};