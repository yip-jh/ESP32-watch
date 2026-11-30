#pragma once
#include "config.hpp"
#include "display/xywh.hpp"
#include "display/anchor.hpp"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>

#include <cstdint>
#include <cstddef>
#include <utility>

struct FontFamily;

/// Multi-line text alignment
enum class Alignment {
    LEFT,
    CENTER,
    RIGHT,
};

using Color = uint16_t;

/// One chunk of text: content and text color
struct TextChunk {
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

    /// Draw a line.
    void drawLine(Point p0, Point p1, Color color);

    /// Draw a one-pixel rectangle outline.
    void drawRect(BoundingBox box, Color color);

    /// Draw a filled rectangle.
    void fillRect(BoundingBox box, Color color);

    /// Draw a circle outline.
    void drawCircle(Point center, int radius, Color color);

    /// Draw a filled circle.
    void fillCircle(Point center, int radius, Color color);

    // ======== TEXT ========

    /// Select the font used by print(), `nullptr` uses the built-in font.
    void setFont(const GFXfont* font);

    /// Select a style from a font family (with bold and italic variants) for print().
    void setFont(const FontFamily& font, bool bold = false, bool italic = false);

    /// Print text with (x,y) as a specified anchor point for the text bounding box.
    /// Multiple lines are aligned using the specified alignment.
    void print(const char* text,
               const Anchor anchor       = Anchor {},
               const Alignment alignment = Alignment::LEFT,
               const uint8_t size        = 1,
               const Color color         = 0);

    /// Print multiple text chunks with (x,y) as a specified anchor point for the text bounding box.
    /// Each chunk can be colored differently even across lines.
    /// Multiple lines are aligned using the specified alignment.
    void print(const TextChunk* textChunks,
               const size_t chunkCount,
               const Anchor anchor       = Anchor {},
               const Alignment alignment = Alignment::LEFT,
               const uint8_t size        = 1);
};
