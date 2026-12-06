#include "views/clock_view.hpp"

#include "display/palette.hpp"
#include "fonts/fonts.hpp"
#include "other/formatted.hpp"

// ======== STATIC HELPERS ========

static Color fieldColor(bool adjusting, ClockView::Field active, ClockView::Field field) {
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

static void drawSecondsBar(Framebuffer& fb, const Box& timeBox, int seconds) {
    const Box track {Point {timeBox.getOrigin().x, timeBox.getOrigin().y + timeBox.getDimensions().h + 8},
                     Dimensions {timeBox.getDimensions().w, 4}};
    fb.fillRect(track, palette::grey);
    const int fillW = track.getDimensions().w * seconds / 60;
    if (fillW > 0)
        fb.fillRect(Box {track.getOrigin(), Dimensions {fillW, 4}}, palette::white);
}

static void drawFooter(Framebuffer& fb, const Grid& grid, const ClockView::Info& info) {
    // Top row = click/press action
    // Bottom row = hold action
    if (info.adjusting) {
        printCell(fb, grid, 0, 0, "< DEC", 1, palette::grey);
        printCell(fb, grid, 0, 1, "FIELD", 1, palette::white);
        printCell(fb, grid, 0, 2, "INC >", 1, palette::grey);
        printCell(fb, grid, 1, 0, "L+R: CANCEL", 1, palette::grey);
        printCell(fb, grid, 1, 1, "HOLD: SAVE", 1, palette::white);
        printCell(fb, grid, 1, 2, "L+R: CANCEL", 1, palette::grey);
    } else {
        printCell(fb, grid, 0, 0, "< PREV", 1, palette::grey);
        printCell(fb, grid, 0, 1, info.syncing ? "CANCEL SYNC" : "SYNC", 1, palette::white);
        printCell(fb, grid, 0, 2, "NEXT >", 1, palette::grey);
        printCell(fb, grid, 1, 1, "HOLD: ADJ", 1, palette::grey);
    }
}

// ======== PUBLIC METHODS ========

void ClockView::init(const Info& info) {
    fb.fillScreen(palette::black);

    prevHour24    = -1;
    prevMinutes   = -1;
    prevSeconds   = -1;
    prevMonthDay  = -1;
    prevMonth     = -1;
    prevYear      = -1;
    prevField     = -1;
    prevAdjusting = !info.adjusting;
    prevUse24hr   = !info.use24hr;
    prevIsAm      = !info.time.isAm;
    prevSyncing   = !info.syncing;

    update(info);
}

void ClockView::update(const Info& info) {
    const Formatted<8> hour {"%02d", info.use24hr ? info.time.hour24 : info.time.hour12};
    const Formatted<8> minutes {"%02d", info.time.minutes};
    const Formatted<8> seconds {"%02d", info.time.seconds};
    const Formatted<4> monthAbbrev {"%.3s", info.time.monthString};
    const Formatted<16> weekday {"%s ", info.time.weekdayString};
    const Formatted<8> monthDay {"%02d", info.time.monthDay};
    const Formatted<8> year {"%04d", info.time.year};

    const bool highlightChanged = (info.adjusting != prevAdjusting) || ((int)info.field != prevField);
    const bool dateChanged =
        (info.time.monthDay != prevMonthDay) || (info.time.month != prevMonth) || (info.time.year != prevYear);
    const bool timeChanged   = (info.time.hour24 != prevHour24) || (info.time.minutes != prevMinutes) ||
                               (info.use24hr != prevUse24hr) || highlightChanged;
    const bool secondChanged = (info.time.seconds != prevSeconds) || highlightChanged;
    const bool ampmChanged   = (info.use24hr != prevUse24hr) || (info.time.isAm != prevIsAm);
    const bool modeChanged   = highlightChanged || (info.syncing != prevSyncing) || (info.use24hr != prevUse24hr);
    const bool footerChanged = (info.adjusting != prevAdjusting) || (info.syncing != prevSyncing);

    if (dateChanged || highlightChanged) {
        fb.fillRect(dateGrid.getBox(), palette::black);
        const Color monthDayColor = (info.adjusting && info.field == Field::MONTHDAY) ? palette::white : palette::grey;
        const Color monthColor    = (info.adjusting && info.field == Field::MONTH) ? palette::white : palette::grey;
        const Color yearColor     = (info.adjusting && info.field == Field::YEAR) ? palette::white : palette::grey;
        const ColoredText dateSections[] = {
            {weekday.string(), palette::grey},
            {monthDay.string(), monthDayColor},
            {" ", palette::grey},
            {monthAbbrev.string(), monthColor},
            {" ", palette::grey},
            {year.string(), yearColor},
        };
        fb.print(dateSections, 6, 1, Position::CENTER, dateGrid.getBox().pointAt(Position::CENTER), TextAlign::CENTER);
    }

    if (timeChanged) {
        fb.fillRect(timeGrid.getBox(), palette::black);
        fb.setFont(font::obel_36pt::bold);
        // Anchor the ink top-left to a fixed point
        // center using a fixed reference string
        const Dimensions ref             = fb.getTextDimensions("00 00", 1);
        const Point anchor               = timeGrid.getBox().pointAt(Position::CENTER) - Offset {ref.w / 2, ref.h / 2};
        const ColoredText timeSections[] = {
            {hour.string(), fieldColor(info.adjusting, info.field, Field::HOURS)},
            {" ", palette::black},
            {minutes.string(), fieldColor(info.adjusting, info.field, Field::MINUTES)},
        };
        fb.print(timeSections, 3, 1, Position::TOP_LEFT, anchor, TextAlign::LEFT);
        fb.setFont(nullptr);
    }

    if (ampmChanged) {
        fb.fillRect(ampmGrid.getBox(), palette::black);
        if (!info.use24hr)
            printCell(fb, ampmGrid, 0, 0, info.time.isAm ? "AM" : "PM", 1, palette::grey);
    }

    if (secondChanged) {
        drawSecondsBar(fb, timeGrid.getBox(), info.time.seconds);
        fb.fillRect(secGrid.getBox(), palette::black);
        printCell(fb, secGrid, 0, 0, seconds.string(), 1, fieldColor(info.adjusting, info.field, Field::SECONDS));
    }

    if (modeChanged) {
        fb.fillRect(modeGrid.getBox(), palette::black);
        if (info.adjusting)
            printCell(fb,
                      modeGrid,
                      0,
                      0,
                      info.use24hr ? "24H" : "12H",
                      1,
                      fieldColor(info.adjusting, info.field, Field::USE_24HR));
        else if (info.syncing)
            printCell(fb, modeGrid, 0, 0, "SYNCING", 1, palette::grey);
    }

    if (footerChanged) {
        fb.fillRect(footerGrid.getBox(), palette::black);
        drawFooter(fb, footerGrid, info);
    }

    prevHour24    = info.time.hour24;
    prevMinutes   = info.time.minutes;
    prevSeconds   = info.time.seconds;
    prevMonthDay  = info.time.monthDay;
    prevMonth     = info.time.month;
    prevYear      = info.time.year;
    prevField     = (int)info.field;
    prevAdjusting = info.adjusting;
    prevUse24hr   = info.use24hr;
    prevIsAm      = info.time.isAm;
    prevSyncing   = info.syncing;
}
