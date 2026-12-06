#pragma once
#include "other/config.hpp"
#include "data/geometry.hpp"

#include <Adafruit_GFX.h>

#include <bitset>
#include <cstdint>
#include <cstddef>
#include <utility>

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

class Framebuffer {
private:
    GFXcanvas16* canvas {nullptr}; ///< Framebuffer
    Adafruit_GFX* gfx {nullptr};   ///< Runtime draw target: canvas if allocation succeeds, else target itself

    /// Get dimensions of text drawn at the current font and size
    /// and the offset required when drawing custom fonts.
    /// The offset should be ADDED to the cursor.
    /// Dimensions can change based on the height of characters;
    /// use top anchoring for consistency if positioning based on text dimensions.
    std::pair<Offset, Dimensions> getOffsetAndDimensions(const char* text);

    static constexpr int tileSize     = config::TILE_SIZE;
    static constexpr int tileColCount = (config::TFT_WIDTH + config::TILE_SIZE - 1) / config::TILE_SIZE;
    static constexpr int tileRowCount = (config::TFT_HEIGHT + config::TILE_SIZE - 1) / config::TILE_SIZE;
    static constexpr size_t tileCount = static_cast<size_t>(tileColCount * tileRowCount);

    /// Array of bits tracking the dirty regions of the screen. Cleared on render().
    /// Each bit corresponds to a square tile of pixels, from the top left, left to right.
    std::bitset<tileCount> dirtyTiles {};

    void markDirty(Box box);

    friend class Display;

public:
    ~Framebuffer() { delete canvas; }

    /// Allocate canvas and select draw target. Called by Display::init()
    /// with the TFT as fallback if allocation fails. Must call before API methods.
    void init(Adafruit_GFX* directTarget);

    // ======== API ========

    /// Sets the backlight brightness.
    void setBrightness(uint8_t brightness);

    /// Fills the entire screen with a color.
    void fillScreen(Color color);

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

    /// Get the dimensions of a piece of text drawn at size `size`.
    /// Can be used before printing to check if the text meets certain spatial requirements.
    Dimensions getTextDimensions(const char* text, const uint8_t size);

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
