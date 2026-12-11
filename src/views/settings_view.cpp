#include "views/settings_view.hpp"

#include "display/palette.hpp"

// ======== STATIC HELPERS ========

static Color fieldColor(bool adjusting, SettingsView::Field active, SettingsView::Field field) {
    if (!adjusting || active == field)
        return palette::white;
    return palette::grey;
}

static void
printCell(Framebuffer& fb, const Grid& grid, int row, int col, const char* text, uint8_t size, Color color) {
    fb.print(text,
             size,
             color,
             Position::CENTER,
             grid.getCell(row, col).getBox().pointAt(Position::CENTER),
             TextAlign::CENTER);
}

static void drawBrightnessBar(Framebuffer& fb, const Box& cellBox, uint8_t brightness) {
    const Box track {Point {cellBox.getOrigin().x, cellBox.getOrigin().y + cellBox.getDimensions().h / 2 - 2},
                     Dimensions {cellBox.getDimensions().w, 4}};
    fb.fillRect(track, palette::grey);
    const int fillW = track.getDimensions().w * brightness / 255;
    if (fillW > 0)
        fb.fillRect(Box {track.getOrigin(), Dimensions {fillW, 4}}, palette::white);
}

static void drawFooter(Framebuffer& fb, const Grid& grid, const SettingsView::Info& info) {
    // Top row = click/press action
    // Bottom row = hold action
    if (info.adjusting) {
        printCell(fb, grid, 0, 0, "< DEC", 1, palette::grey);
        printCell(fb, grid, 0, 1, "FIELD", 1, palette::white);
        printCell(fb, grid, 0, 2, "INC >", 1, palette::grey);
        printCell(fb, grid, 1, 1, "HOLD: EXIT", 1, palette::white);
        return;
    }
    printCell(fb, grid, 0, 0, "< PREV", 1, palette::grey);
    printCell(fb, grid, 0, 1, "ADJUST", 1, palette::white);
    printCell(fb, grid, 0, 2, "NEXT >", 1, palette::grey);
    printCell(fb, grid, 1, 1, "HOLD: ADJ", 1, palette::grey);
}

// ======== PUBLIC METHODS ========

void SettingsView::init(const Info& info) {
    fb.fillScreen(palette::black);
    printCell(fb, titleGrid, 0, 0, "SETTINGS", 1, palette::grey);

    prevField      = -1;
    prevAdjusting  = !info.adjusting;
    prevBrightness = -1;
    prevAlwaysOn   = !info.alwaysOn;

    update(info);
}

void SettingsView::update(const Info& info) {
    const bool highlightChanged  = (info.adjusting != prevAdjusting) || ((int)info.field != prevField);
    const bool brightnessChanged = ((int)info.brightness != prevBrightness) || highlightChanged;
    const bool alwaysOnChanged   = (info.alwaysOn != prevAlwaysOn) || highlightChanged;
    const bool footerChanged     = (info.adjusting != prevAdjusting) || ((int)info.field != prevField);

    if (brightnessChanged) {
        fb.fillRect(brightnessGrid.getBox(), palette::black);
        printCell(fb, brightnessGrid, 0, 0, "brightness", 1, fieldColor(info.adjusting, info.field, Field::BRIGHTNESS));
        drawBrightnessBar(fb, brightnessGrid.getCell(1, 0).getBox(), info.brightness);
    }

    if (alwaysOnChanged) {
        fb.fillRect(alwaysOnGrid.getBox(), palette::black);
        printCell(fb, alwaysOnGrid, 0, 0, "always on", 1, fieldColor(info.adjusting, info.field, Field::ALWAYS_ON));
        printCell(fb,
                  alwaysOnGrid,
                  1,
                  0,
                  info.alwaysOn ? "enabled" : "disabled",
                  1,
                  info.alwaysOn ? palette::white : palette::grey);
    }

    if (highlightChanged) {
        fb.fillRect(shutdownGrid.getBox(), palette::black);
        printCell(fb, shutdownGrid, 0, 0, "shutdown", 1, fieldColor(info.adjusting, info.field, Field::SHUTDOWN));
        if (info.adjusting && info.field == Field::SHUTDOWN)
            printCell(fb, shutdownGrid, 1, 0, "hold left and right to shutdown", 1, palette::grey);
    }

    if (footerChanged) {
        fb.fillRect(footerGrid.getBox(), palette::black);
        drawFooter(fb, footerGrid, info);
    }

    prevField      = (int)info.field;
    prevAdjusting  = info.adjusting;
    prevBrightness = (int)info.brightness;
    prevAlwaysOn   = info.alwaysOn;
}
