#include "screens/clock_screen.hpp"
#include "screens/screen.hpp"
#include "data/time_fields.hpp"
#include "display/display.hpp"
#include "display/palette.hpp"

#include <cstdio>

// ======== PRIVATE METHODS ========

void ClockScreen::onFocus() {
    adjusting     = false;
    syncRequested = false;
    stream.println("clock screen entered");
}

void ClockScreen::onUnfocus() {
    if (syncRequested)
        clock.cancelSync();
    adjusting     = false;
    syncRequested = false;
    stream.println("clock screen exited");
}

// ======== HELPERS =========

static int daysInMonth(int month, int year) {
    static constexpr int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2) {
        const bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return isLeapYear ? 29 : 28;
    }
    return days[month - 1];
}

// ======== PRIVATE DISPLAY METHODS ========

void ClockScreen::draw() {
    display.fillScreen(palette::white);

    auto colorFor = [&](AdjustmentField field) -> uint16_t {
        return (adjusting && adjustmentField == field) ? palette::red : palette::black;
    };

    char buf[8];

    const int weekdayLen {static_cast<int>(strlen(tf.weekdayString))};
    display.drawText((config::TFT_WIDTH - weekdayLen * 12) / 2, 30, tf.weekdayString, 2, palette::black);

    snprintf(buf, sizeof(buf), "%02d", use_24hr ? tf.hour24 : tf.hour12);
    display.drawText(45, 85, buf, 4, colorFor(HOURS));
    display.drawText(93, 85, ":", 4, palette::black);
    snprintf(buf, sizeof(buf), "%02d", tf.minutes);
    display.drawText(117, 85, buf, 4, colorFor(MINUTES));
    if (!use_24hr)
        display.drawText(171, 85, tf.isAm ? "AM" : "PM", 2, palette::black);
    snprintf(buf, sizeof(buf), "%02d", tf.seconds);
    display.drawText(171, 101, buf, 2, colorFor(SECONDS));

    char monthAbbrev[4];
    snprintf(monthAbbrev, sizeof(monthAbbrev), "%.3s", tf.monthString);
    snprintf(buf, sizeof(buf), "%02d", tf.monthDay);
    display.drawText(54, 145, buf, 2, colorFor(MONTHDAY));
    display.drawText(90, 145, monthAbbrev, 2, colorFor(MONTH));
    snprintf(buf, sizeof(buf), "%04d", tf.year);
    display.drawText(138, 145, buf, 2, colorFor(YEAR));

    if (adjusting) {
        display.drawText(102, 175, use_24hr ? "24H" : "12H", 2, colorFor(USE_24HR));
        display.drawText(5, 220, "decrease", 1, palette::black);
        display.drawText(80, 220, "change field\napply", 1, palette::black);
        display.drawText(180, 220, "increase", 1, palette::black);
    } else {
        display.drawText(100, 220, "adjust", 1, palette::black);
        if (syncRequested && clock.isSyncing())
            display.drawText(96, 175, "syncing", 1, palette::orange);
    }

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit ClockScreen::update() {
    auto exit = Screen::Exit::NONE;
    if (!focused)
        return exit;

    // Get button events and states used
    const bool centerClicked = buttonManager.getEvent(Button::Name::CENTER) == Button::Event::CLICKED;
    const bool centerHeld    = buttonManager.getEvent(Button::Name::CENTER) == Button::Event::HELD;
    const bool leftPressed   = buttonManager.getEvent(Button::Name::LEFT) == Button::Event::PRESSED;
    const bool rightPressed  = buttonManager.getEvent(Button::Name::RIGHT) == Button::Event::PRESSED;

    const bool leftAndRightHolding = (buttonManager.getState(Button::Name::LEFT) == Button::State::HOLDING) &&
                                     (buttonManager.getState(Button::Name::RIGHT) == Button::State::HOLDING);

    // Normal mode
    if (!adjusting) {
        tf = clock.getTimeFields(); // update time

        if (syncRequested && !clock.isSyncing())
            syncRequested = false;

        // Center button held: cancel sync and enter adjusting mode
        if (centerHeld) {
            if (syncRequested) {
                clock.cancelSync();
                syncRequested = false;
            }
            stream.println("entered adjustment mode");
            adjustmentField = HOURS;
            savedMonthDay   = tf.monthDay;
            stream.printf("adjusting field %i\n", adjustmentField);
            adjusting = true;
        }

        // Center button clicked: request time sync
        else if (centerClicked && !syncRequested) {
            stream.println("sync requested");
            clock.requestSync();
            syncRequested = true;
        }

        // Left/right: exit
        if (leftPressed)
            exit = Screen::Exit::LEFT;
        else if (rightPressed)
            exit = Screen::Exit::RIGHT;
    }

    // Adjustment mode
    else {
        // Center button clicked: change adjusting field
        if (centerClicked) {
            adjustmentField = (adjustmentField == HOURS)      ? MINUTES
                              : (adjustmentField == MINUTES)  ? SECONDS
                              : (adjustmentField == SECONDS)  ? MONTHDAY
                              : (adjustmentField == MONTHDAY) ? MONTH
                              : (adjustmentField == MONTH)    ? YEAR
                              : (adjustmentField == YEAR)     ? USE_24HR
                                                              : HOURS;

            stream.printf("adjusting field %i\n", adjustmentField);
        }

        // Left/right button: adjust field
        if (leftPressed || rightPressed) {
            const bool increasing = rightPressed;

            if (adjustmentField == USE_24HR)
                use_24hr = !use_24hr;
            else {
                int& value = (adjustmentField == SECONDS)    ? tf.seconds
                             : (adjustmentField == MINUTES)  ? tf.minutes
                             : (adjustmentField == HOURS)    ? tf.hour24
                             : (adjustmentField == MONTHDAY) ? tf.monthDay
                             : (adjustmentField == MONTH)    ? tf.month
                                                             : tf.year;

                if (increasing)
                    ++value;
                else
                    --value;

                // Hours/minutes/seconds: wrap
                if (adjustmentField == SECONDS || adjustmentField == MINUTES)
                    value = (value < 0) ? 59 : (value > 59) ? 0 : value;
                else if (adjustmentField == HOURS)
                    value = (value < 0) ? 23 : (value > 23) ? 0 : value;
                else if (adjustmentField == MONTHDAY) {
                    // monthDay: wrap with awareness of current month
                    int max       = daysInMonth(tf.month, tf.year);
                    value         = (value < 1) ? max : (value > max) ? 1 : value;
                    savedMonthDay = value;
                } else {
                    // month/year: first wrap raw month/year value
                    if (adjustmentField == MONTH)
                        value = (value < 1) ? 12 : (value > 12) ? 1 : value;
                    else if (adjustmentField == YEAR)
                        value = (value < 1970) ? config::MAX_YEAR : (value > config::MAX_YEAR) ? 1970 : value;

                    // then handle invalidation of monthDay
                    tf.monthDay = savedMonthDay; // restore saved uncapped monthDay first
                    int max     = daysInMonth(tf.month, tf.year);
                    if (tf.monthDay > max)
                        tf.monthDay = max; // then cap again
                }
            }

            TimeFields::regenerate(tf);
        }

        // Center button held: save changes exit adjusting mode
        if (centerHeld) {
            stream.println("time set");
            clock.setTime(tf);
            syncRequested = false;
            stream.println("exited adjustment mode");
            adjusting = false;
        }

        // Left+right held: discard changes and exit adjustment mode
        else if (leftAndRightHolding) {
            stream.println("discarded changes");
            stream.println("exited adjustment mode");
            adjusting = false;
        }
    }

    draw();

    return exit;
}