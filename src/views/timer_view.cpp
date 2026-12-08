#include "views/timer_view.hpp"

#include "display/palette.hpp"
#include "fonts/fonts.hpp"
#include "other/formatted.hpp"

#include <Arduino.h>

#include <algorithm>

// ======== STATIC HELPERS ========

static Color fieldColor(bool setting, bool ended, TimerView::Field active, TimerView::Field field) {
    if (setting)
        return (active == field) ? palette::white : palette::grey;
    return ended ? palette::grey : palette::white;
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

static void drawDonePopup(Framebuffer& fb, const Grid& grid) {
    fb.fillRect(grid.getBox(), palette::orangered);
    printCell(fb, grid, 0, 0, "TIMER DONE", 1, palette::black);
}

static void drawProgressBar(Framebuffer& fb, const Box& timeBox, int remainingMs, int totalMs) {
    const Box track {Point {timeBox.getOrigin().x, timeBox.getOrigin().y + timeBox.getDimensions().h + 8},
                     Dimensions {timeBox.getDimensions().w, 4}};
    fb.fillRect(track, palette::grey);
    if (totalMs > 0) {
        const int fillW = std::min(track.getDimensions().w, track.getDimensions().w * remainingMs / totalMs);
        if (fillW > 0)
            fb.fillRect(Box {track.getOrigin(), Dimensions {fillW, 4}}, palette::white);
    }
}

static void drawFooter(Framebuffer& fb, const Grid& grid, const TimerView::Info& info) {
    // Top row = press action
    // bottom row = hold action
    if (info.setting) {
        printCell(fb, grid, 0, 0, "< DEC", 1, palette::grey);
        printCell(fb, grid, 0, 1, "FIELD", 1, palette::white);
        printCell(fb, grid, 0, 2, "INC >", 1, palette::grey);
        printCell(fb, grid, 1, 0, "L+R: CANCEL", 1, palette::grey);
        printCell(fb, grid, 1, 1, "HOLD: SAVE", 1, palette::white);
        printCell(fb, grid, 1, 2, "L+R: CANCEL", 1, palette::grey);
        return;
    }
    if (!info.entered) {
        printCell(fb, grid, 0, 0, "< PREV", 1, palette::grey);
        printCell(fb, grid, 0, 1, info.ended ? "RESET" : "ENTER", 1, palette::white);
        printCell(fb, grid, 0, 2, "NEXT >", 1, palette::grey);
        return;
    }
    printCell(fb, grid, 0, 0, info.ended ? "RESET" : (info.running ? "STOP" : "START"), 1, palette::white);
    printCell(fb, grid, 0, 1, "EXIT", 1, palette::grey);
    printCell(fb, grid, 0, 2, "SET", 1, palette::white);
    printCell(fb, grid, 1, 0, "HOLD: RESET", 1, palette::grey);
    printCell(fb, grid, 1, 2, "HOLD: ZERO", 1, palette::grey);
}

// ======== PUBLIC METHODS ========

void TimerView::init(const Info& info) {
    fb.fillScreen(palette::black);
    printCell(fb, titleGrid, 0, 0, "TIMER", 1, palette::grey);

    prevHour        = -1;
    prevMinutes     = -1;
    prevSeconds     = -1;
    prevMs          = -1;
    prevRemainingMs = -1;
    prevStartMs     = -1;
    prevField       = -1;
    prevEntered     = !info.entered;
    prevSetting     = !info.setting;
    prevRunning     = !info.running;
    prevEnded       = !info.ended;

    update(info);
}

void TimerView::update(const Info& info) {
    if (info.overlay && info.ended) {
        drawDonePopup(fb, doneGrid);
        return;
    }

    const Formatted<8> hour {"%02u", static_cast<unsigned>(info.time.h)};
    const Formatted<8> minutes {"%02u", static_cast<unsigned>(info.time.m)};
    const Formatted<8> seconds {"%02u", static_cast<unsigned>(info.time.s)};
    const Formatted<8> ms {"%03u", static_cast<unsigned>(info.time.ms)};

    const int remainingMs = static_cast<int>(info.remaining.toMs());
    const int startMs     = static_cast<int>(info.startDuration.toMs());

    const bool blinkOn          = info.ended && !info.setting && (((millis() / 500) % 2) == 0);
    const bool blinkChanged     = (blinkOn != prevBlinkOn);
    const bool endedChanged     = (info.ended != prevEnded);
    const bool highlightChanged = (info.setting != prevSetting) || ((int)info.field != prevField);
    const bool timeChanged   = ((int)info.time.h != prevHour) || ((int)info.time.m != prevMinutes) ||
                               ((int)info.time.s != prevSeconds) || ((int)info.time.ms != prevMs) || highlightChanged ||
                               endedChanged || blinkChanged;
    const bool barChanged    = (remainingMs != prevRemainingMs) || (startMs != prevStartMs);
    const bool footerChanged = (info.setting != prevSetting) || (info.entered != prevEntered) ||
                               (info.running != prevRunning) || (info.ended != prevEnded);

    if (timeChanged) {
        fb.fillRect(timeGrid.getBox(), palette::black);
        fb.setFont(font::obel_7pt::bold);
        const Dimensions ref  = fb.getTextDimensions("00:00:00.000", 2);
        const Point anchor    = timeGrid.getBox().pointAt(Position::CENTER) - Offset {ref.w / 2, ref.h / 2};
        const bool blinkWhite = info.ended && !info.setting && blinkOn;
        const Color sepColor  = (!info.setting && (!info.ended || blinkOn)) ? palette::white : palette::grey;
        const Color hourColor =
            blinkWhite ? palette::white : fieldColor(info.setting, info.ended, info.field, Field::HOURS);
        const Color minutesColor =
            blinkWhite ? palette::white : fieldColor(info.setting, info.ended, info.field, Field::MINUTES);
        const Color secondsColor =
            blinkWhite ? palette::white : fieldColor(info.setting, info.ended, info.field, Field::SECONDS);
        const ColoredText timeSections[] = {
            {hour.string(), hourColor},
            {":", sepColor},
            {minutes.string(), minutesColor},
            {":", sepColor},
            {seconds.string(), secondsColor},
            {".", sepColor},
            {ms.string(), sepColor},
        };
        fb.print(timeSections, 7, 2, Position::TOP_LEFT, anchor, TextAlign::LEFT);
        fb.setFont(nullptr);
    }

    if (barChanged)
        drawProgressBar(fb, timeGrid.getBox(), remainingMs, startMs);

    if (footerChanged) {
        fb.fillRect(footerGrid.getBox(), palette::black);
        drawFooter(fb, footerGrid, info);
    }

    prevHour        = info.time.h;
    prevMinutes     = info.time.m;
    prevSeconds     = info.time.s;
    prevMs          = info.time.ms;
    prevRemainingMs = remainingMs;
    prevStartMs     = startMs;
    prevField       = (int)info.field;
    prevEntered     = info.entered;
    prevSetting     = info.setting;
    prevRunning     = info.running;
    prevEnded       = info.ended;
    prevBlinkOn     = blinkOn;
}
