#include "views/stopwatch_view.hpp"

#include "display/palette.hpp"
#include "fonts/fonts.hpp"
#include "other/formatted.hpp"

#include <algorithm>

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

static void
printCellLeft(Framebuffer& fb, const Grid& grid, int row, int col, const char* text, uint8_t size, Color color) {
    fb.print(text,
             size,
             color,
             Position::TOP_LEFT,
             grid.getCell(row, col).getBox().pointAt(Position::TOP_LEFT),
             TextAlign::LEFT);
}

static void drawLapBar(Framebuffer& fb, const Box& timeBox, unsigned long elapsedMs, unsigned long previousMs) {
    const Box track {Point {timeBox.getOrigin().x, timeBox.getOrigin().y + timeBox.getDimensions().h + 8},
                     Dimensions {timeBox.getDimensions().w, 4}};
    fb.fillRect(track, palette::grey);

    // First lap: bar is grey
    if (previousMs == 0)
        return;

    // Second lap onward: bar is filled in proportion to the last lap time
    const int trackW {track.getDimensions().w};
    const unsigned long long fillW64 {static_cast<unsigned long long>(trackW) * elapsedMs / previousMs};
    const int fillW {(fillW64 > static_cast<unsigned long long>(trackW)) ? trackW : static_cast<int>(fillW64)};
    if (fillW > 0)
        fb.fillRect(Box {track.getOrigin(), Dimensions {fillW, 4}}, palette::orangered);
}

static void drawFooter(Framebuffer& fb, const Grid& grid, const StopwatchView::Info& info) {
    // Top row = click/press action
    // Bottom row = hold action
    if (!info.entered) {
        printCell(fb, grid, 0, 0, "< PREV", 1, palette::grey);
        printCell(fb, grid, 0, 1, "ENTER", 1, palette::white);
        printCell(fb, grid, 0, 2, "NEXT >", 1, palette::grey);
        return;
    }
    printCell(fb, grid, 0, 0, info.running ? "STOP" : "START", 1, palette::white);
    printCell(fb, grid, 0, 1, "EXIT", 1, palette::grey);
    printCell(fb, grid, 0, 2, info.running ? "LAP" : "SCROLL", 1, palette::white);
    printCell(fb, grid, 1, 0, "HOLD: RESET", 1, palette::grey);
}

// ======== PUBLIC METHODS ========

void StopwatchView::init(const Info& info) {
    fb.fillScreen(palette::black);
    printCell(fb, titleGrid, 0, 0, "STOPWATCH", 1, palette::orangered);

    hourValue.reset();
    minutesValue.reset();
    secondsValue.reset();
    msValue.reset();
    lapCountValue.reset();
    excludedValue.reset();
    enteredValue.reset();
    runningValue.reset();
    cappedValue.reset();

    update(info);
}

void StopwatchView::update(const Info& info) {
    const Formatted<32> time {"%02u:%02u:%02u.%03u",
                              static_cast<unsigned>(info.time.h),
                              static_cast<unsigned>(info.time.m),
                              static_cast<unsigned>(info.time.s),
                              static_cast<unsigned>(info.time.ms)};

    hourValue.update(static_cast<int>(info.time.h));
    minutesValue.update(static_cast<int>(info.time.m));
    secondsValue.update(static_cast<int>(info.time.s));
    msValue.update(static_cast<int>(info.time.ms));
    lapCountValue.update(static_cast<int>(info.lapCount));
    excludedValue.update(static_cast<int>(info.excluded));
    enteredValue.update(info.entered);
    runningValue.update(info.running);
    cappedValue.update(info.capped);

    // Lap progress is relative to the previous lap; the first lap has no reference
    unsigned long currentLapMs {0};
    unsigned long previousLapMs {0};
    if (info.laps && info.lapCount >= 1) {
        const size_t lapCount = std::min(info.lapCount, info.laps->size());
        currentLapMs          = (*info.laps)[lapCount - 1].duration.toMs();
        if (lapCount >= 2)
            previousLapMs = (*info.laps)[lapCount - 2].duration.toMs();
    }

    const bool timeChanged   = hourValue.changed() || minutesValue.changed() || secondsValue.changed()
                               || msValue.changed() || cappedValue.changed();
    const bool barChanged    = timeChanged || lapCountValue.changed();
    const bool lapsChanged   = timeChanged || lapCountValue.changed() || excludedValue.changed();
    const bool footerChanged = enteredValue.changed() || runningValue.changed();

    if (timeChanged) {
        fb.fillRect(timeGrid.getBox(), palette::black);
        fb.setFont(font::obel_7pt::bold);
        const Dimensions ref = fb.getTextDimensions("00:00:00.000", 2);
        const Point anchor   = timeGrid.getBox().pointAt(Position::CENTER) - Offset {ref.w / 2, ref.h / 2};
        fb.print(time.string(),
                 2,
                 info.capped ? palette::grey : palette::white,
                 Position::TOP_LEFT,
                 anchor,
                 TextAlign::LEFT);
        fb.setFont(nullptr);
    }

    if (barChanged)
        drawLapBar(fb, timeGrid.getBox(), currentLapMs, previousLapMs);

    if (lapsChanged && info.laps) {
        fb.fillRect(lapsGrid.getBox(), palette::black);

        const size_t lapCount     = std::min(info.lapCount, info.laps->size());
        const size_t excluded     = std::min(info.excluded, lapCount);
        const size_t lapsOnScreen = (lapCount <= lapSlots)                 ? lapCount
                                    : (lapCount % 2 == 1 && excluded == 0) ? lapSlots - 1
                                                                           : lapSlots;

        const size_t start = (lapCount <= lapsOnScreen) ? 0 : lapCount - lapsOnScreen - excluded;
        const size_t end   = lapCount - excluded; ///< Exclusive

        for (size_t i = start, screenIndex = 0; i < end; ++i, ++screenIndex) {
            const Duration lapDuration {(*info.laps)[i].duration};
            const Formatted<32> lap {"%02u %02u:%02u:%02u.%03u",
                                     static_cast<unsigned>((*info.laps)[i].number),
                                     static_cast<unsigned>(lapDuration.h),
                                     static_cast<unsigned>(lapDuration.m),
                                     static_cast<unsigned>(lapDuration.s),
                                     static_cast<unsigned>(lapDuration.ms)};
            printCellLeft(fb,
                          lapsGrid,
                          static_cast<int>(screenIndex / 2),
                          static_cast<int>(screenIndex % 2),
                          lap.string(),
                          1,
                          palette::grey);
        }
    }

    if (footerChanged) {
        fb.fillRect(footerGrid.getBox(), palette::black);
        drawFooter(fb, footerGrid, info);
    }
}
