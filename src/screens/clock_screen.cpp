#include "screens/clock_screen.hpp"
#include "screens/screen.hpp"
#include "data/time_fields.hpp"
#include "display/display.hpp"
#include "display/palette.hpp"

#include <cstdio>

// ======== PRIVATE METHODS ========

void ClockScreen::onFocus() {
    adjusting = false;
    stream.println("clock screen entered");
}

void ClockScreen::onUnfocus() {
    adjusting = false;
    stream.println("clock screen exited");
}

// ======== PRIVATE DISPLAY METHODS ========

void ClockScreen::draw() {
    display.fillScreen(palette::white);

    auto colorFor = [&](AdjustmentField field) -> uint16_t {
        return (adjusting && adjustingField == field) ? palette::red : palette::black;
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
        display.drawText(171, 85, tf.isAm ? "AM" : "PM", 2, colorFor(USE_24HR));
    snprintf(buf, sizeof(buf), "%02d", tf.seconds);
    display.drawText(171, 101, buf, 2, colorFor(SECONDS));

    char monthAbbrev[4];
    snprintf(monthAbbrev, sizeof(monthAbbrev), "%.3s", tf.monthString);
    snprintf(buf, sizeof(buf), "%02d", tf.monthDay);
    display.drawText(54, 145, buf, 2, colorFor(MONTHDAY));
    display.drawText(90, 145, monthAbbrev, 2, colorFor(MONTH));
    snprintf(buf, sizeof(buf), "%04d", tf.year);
    display.drawText(138, 145, buf, 2, colorFor(YEAR));

    if (clock.isSyncing())
        display.drawText(193, 220, "syncing", 1, palette::red);
    if (adjusting)
        display.drawText(5, 220, "adjusting", 1, palette::blue);
    display.render();
}

// ======== PUBLIC METHODS ========

/// Controls:
/// When focused and not adjusting: left and right change screen.
/// Hold the middle button to enter adjustment mode.
/// In adjustment mode:
/// - press middle button to cycle through fields.
/// - press left/right buttons to decrease/increase the selected field.
/// - hold middle button to save changes and exit.
/// - hold left and right buttons together to discard changes and exit.
Screen::Exit ClockScreen::update() {
    auto exit = Screen::Exit::NONE;

    // Get button events used
    const bool centerPressed = buttonManager.getEvent(Button::Name::CENTER) == Button::Event::PRESSED;
    const bool centerHeld    = buttonManager.getEvent(Button::Name::CENTER) == Button::Event::HELD;
    const bool leftPressed   = buttonManager.getEvent(Button::Name::LEFT) == Button::Event::PRESSED;
    const bool rightPressed  = buttonManager.getEvent(Button::Name::RIGHT) == Button::Event::PRESSED;
    const bool leftHeldDown  = buttonManager.getEvent(Button::Name::LEFT) == Button::Event::HELD_DOWN;
    const bool rightHeldDown = buttonManager.getEvent(Button::Name::RIGHT) == Button::Event::HELD_DOWN;

    if (!focused)
        return Screen::Exit::NONE;

    // Normal mode
    if (!adjusting) {
        tf = clock.getTimeFields(); // update time

        // Center button held: enter adjusting mode
        if (centerHeld) {
            stream.println("entered adjustment mode");
            adjustingField = HOURS;
            stream.printf("adjusting field %i\n", adjustingField);
            adjusting = true;
        }

        // Left/right: exit
        if (leftPressed)
            exit = Screen::Exit::LEFT;
        else if (rightPressed)
            exit = Screen::Exit::RIGHT;
    }

    // Adjustment mode
    else {
        // Center button pressed: change adjusting field
        if (centerPressed) {
            adjustingField = (adjustingField + 1) % fieldCount;
            stream.printf("adjusting field %i\n", adjustingField);
        }

        // Left/right button: adjust field
        if (leftPressed || rightPressed) {
            const bool increasing = rightPressed;
            const AdjustmentField field {static_cast<AdjustmentField>(adjustingField)};

            if (field == USE_24HR) {
                use_24hr = !use_24hr;
            } else {
                int& ref = (field == SECONDS)    ? tf.seconds
                           : (field == MINUTES)  ? tf.minutes
                           : (field == HOURS)    ? tf.hour24
                           : (field == MONTHDAY) ? tf.monthDay
                           : (field == MONTH)    ? tf.month
                                                 : tf.year;

                if (increasing)
                    ++ref;
                else
                    --ref;

                // For hours/minutes/seconds, wrap
                if (field == SECONDS || field == MINUTES)
                    ref = (ref < 0) ? 59 : (ref > 59) ? 0 : ref;
                else if (field == HOURS)
                    ref = (ref < 0) ? 23 : (ref > 23) ? 0 : ref;

                // For monthday/month/year, rollover
                TimeFields::regenerate(tf);
            }
        }

        // Center button held: save changes exit adjusting mode
        if (centerHeld) {
            stream.println("time set");
            clock.setTime(tf);
            stream.println("exited adjustment mode");
            adjusting = false;
        }

        // Left+right held: discard changes and exit adjustment mode
        else if (leftHeldDown && rightHeldDown) {
            stream.println("discarded changes");
            stream.println("exited adjustment mode");
            adjusting = false;
        }
    }

    // Draw items
    draw();

    return exit;
}