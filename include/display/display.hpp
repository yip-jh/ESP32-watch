#pragma once
#include "other/config.hpp"
#include "data/geometry.hpp"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>

#include <cstdint>
#include <cstddef>
#include <utility>

struct FontFamily;

/// Multi-line text alignment
enum class TextAlign {
    LEFT,
    CENTER,
    RIGHT,
};

using Color = uint16_t;

/// One colored piece of text.
struct ColoredText {
    const char* text;
    Color color;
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

public:
    Display() : st7789(&SPI, config::TFT_CS, config::TFT_DC, config::TFT_RES) {
    }
    ~Display() {
        delete canvas;
    }

    /// Init backlight, SPI, screen and rotation, try framebuffer allocation. Must call before API methods
    void init();

    /// Render the framebuffer. If framebuffer allocation fails, graphics are drawn directly and this does nothing
    void render();

    // ======== API ========

    /// Sets the backlight brightness.
    void setBrightness(uint8_t brightness);

    /// Fills the entire screen with a color.
    void fillScreen(uint16_t color);

    // ======== SHAPES ========

    /// Draw a line between 2 points
    void drawLine(Point p0, Point p1, Color color);

    /// Draw a rectangle
    void drawRect(Box box, Color color);
    void fillRect(Box box, Color color);

    /// Draw a circle
    void drawCircle(Point center, int radius, Color color);
    void fillCircle(Point center, int radius, Color color);

    // ======== TEXT ========

    /// Select the font used by print(), `nullptr` uses the built-in font.
    void setFont(const GFXfont* font);

    /// Select a style from a font family (with bold and italic variants) for print().
    void setFont(const FontFamily& font, bool bold = false, bool italic = false);

    /// Get the dimensions of a piece of text drawn at size `size`.
    /// Can be used before printing to check if the text meets certain spatial requirements.
    Dimensions getDimensions(const char* text, const uint8_t size);

    /// Print text at size `size` in color `color`.
    /// The text is printed with point `point` at position `position` of the text's bounding box.
    /// Multiple lines aligned according to `alignment`.
    void print(const char* text,
               const uint8_t size,
               const Color color,
               const Position position,
               const Point point,
               const TextAlign alignment = TextAlign::LEFT);

    /// Print multiple pieces of colored text at size `size`.
    /// The text is printed with point `point` at position `position` of the text's bounding box.
    /// Multiple lines are aligned according to `alignment`.
    void print(const ColoredText sections[],
               const size_t count,
               const uint8_t size,
               const Position position,
               const Point point,
               const TextAlign alignment = TextAlign::LEFT);
};
