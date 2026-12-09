#include "views/media_view.hpp"

#include "display/palette.hpp"
#include "fonts/fonts.hpp"

#include <Arduino.h>

// ======== STATIC HELPERS ========

static void
printCell(Framebuffer& fb, const Grid& grid, int row, int col, const char* text, uint8_t size, Color color) {
    fb.print(text,
             size,
             color,
             Position::CENTER,
             grid.getCell(row, col).getBox().pointAt(Position::CENTER),
             TextAlign::CENTER);
}

static void drawSpectrum(Framebuffer& fb,
                         const Box& specBox,
                         bool active,
                         std::array<Oscillator<float>, MediaView::barCount>& oscillators) {
    fb.fillRect(specBox, palette::black);

    constexpr int spectrumBarW      = 10;
    constexpr int spectrumGap       = 3;
    constexpr int spectrumBaselineH = 4;

    const Point origin {specBox.getOrigin()};
    const int baseY {origin.y + specBox.getDimensions().h};
    const int barsW {static_cast<int>(MediaView::barCount) * spectrumBarW +
                     (static_cast<int>(MediaView::barCount) - 1) * spectrumGap};
    const int startX {origin.x + (specBox.getDimensions().w - barsW) / 2};
    fb.fillRect(Box {Point {startX, baseY - spectrumBaselineH}, Dimensions {barsW, spectrumBaselineH}}, palette::grey);

    if (!active)
        return;

    const int maxH {specBox.getDimensions().h - spectrumBaselineH - 2};
    const float half {(MediaView::barCount - 1) * 0.5f};
    for (size_t i = 0; i < MediaView::barCount; ++i) {
        oscillators[i].update();
        // U-shaped envelope: higher at both ends, lower in the middle.
        const float t   = (static_cast<float>(i) - half) / half;
        const float env = 0.2f + 0.7f * t * t;
        int h           = static_cast<int>(env * maxH * (0.75f + 0.5f * oscillators[i].getValue()));
        if (h > maxH)
            h = maxH;
        if (h > 0) {
            const int x = startX + static_cast<int>(i) * (spectrumBarW + spectrumGap);
            fb.fillRect(Box {Point {x, baseY - spectrumBaselineH - h}, Dimensions {spectrumBarW, h}}, palette::white);
        }
    }
}

static void drawFooter(Framebuffer& fb, const Grid& grid, const MediaView::Info& info) {
    // Top row = press action, bottom row = hold action, columns = left/center/right buttons.
    switch (info.mode) {
        case MediaView::Mode::UNENTERED:
            printCell(fb, grid, 0, 0, "< PREV", 1, palette::grey);
            printCell(fb,
                      grid,
                      0,
                      1,
                      info.connected ? "PLAY/PAUSE" : (info.begun ? "CANCEL PAIR" : "PAIR"),
                      1,
                      palette::white);
            printCell(fb, grid, 0, 2, "NEXT >", 1, palette::grey);
            if (info.connected)
                printCell(fb, grid, 1, 1, "HOLD: MODES", 1, palette::grey);
            return;

        case MediaView::Mode::TRACK:
            printCell(fb, grid, 0, 0, "PREV TRACK", 1, palette::white);
            printCell(fb, grid, 0, 2, "NEXT TRACK", 1, palette::white);
            break;

        case MediaView::Mode::VOLUME:
            printCell(fb, grid, 0, 0, "VOL DOWN", 1, palette::white);
            printCell(fb, grid, 0, 2, "VOL UP", 1, palette::white);
            break;

        case MediaView::Mode::PLAYBACK:
            printCell(fb, grid, 0, 0, "REWIND", 1, palette::white);
            printCell(fb, grid, 0, 2, "FORWARD", 1, palette::white);
            break;
    }
    printCell(fb, grid, 0, 1, "MODE", 1, palette::grey);
    printCell(fb, grid, 1, 0, "L+R: END", 1, palette::grey);
    printCell(fb, grid, 1, 1, "HOLD: EXIT", 1, palette::grey);
    printCell(fb, grid, 1, 2, "L+R: END", 1, palette::grey);
}

// ======== PUBLIC METHODS ========

void MediaView::init(const Info& info) {
    fb.fillScreen(palette::black);
    printCell(fb, titleGrid, 0, 0, "MEDIA", 1, palette::grey);

    prevMode      = -1;
    prevConnected = !info.connected;
    prevBegun     = !info.begun;

    update(info);
}

void MediaView::update(const Info& info) {
    const bool modeChanged   = ((int)info.mode != prevMode);
    const bool connChanged   = (info.connected != prevConnected);
    const bool begunChanged  = (info.begun != prevBegun);
    const bool footerChanged = modeChanged || connChanged || begunChanged;

    if (begunChanged) {
        fb.fillRect(pairingGrid.getBox(), palette::black);
        if (info.begun)
            printCell(fb, pairingGrid, 0, 0, "PAIRING", 1, palette::grey);
    }

    if (connChanged) {
        fb.fillRect(connGrid.getBox(), palette::black);
        fb.setFont(font::obel_7pt::bold);
        if (info.connected)
            printCell(fb, connGrid, 0, 0, "CONNECTED", 2, palette::white);
        else
            printCell(fb, connGrid, 0, 0, "DISCONNECTED", 2, palette::grey);
        fb.setFont(nullptr);
    }

    // Spectrum animates continuously while connected, flat otherwise.
    if (info.connected)
        drawSpectrum(fb, specGrid.getBox(), true, oscillators);
    else if (connChanged)
        drawSpectrum(fb, specGrid.getBox(), false, oscillators);

    if (footerChanged) {
        fb.fillRect(footerGrid.getBox(), palette::black);
        drawFooter(fb, footerGrid, info);
    }

    prevMode      = (int)info.mode;
    prevConnected = info.connected;
    prevBegun     = info.begun;
}
