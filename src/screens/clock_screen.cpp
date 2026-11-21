#include "screens/clock_screen.hpp"
#include "screens/screen.hpp"
#include "display/display.hpp"

#include <cstdio>

static time_t lastSecond {61};

void ClockScreen::focus() {
    Serial.println("clock screen entered");
    focused = true;
}

void ClockScreen::unfocus() {
    Serial.println("clock screen exited");
    focused = false;
}

Screen::Exit ClockScreen::update() {
    Screen::Exit exit = Screen::Exit::NONE;
    if (focused) {
        if (buttonManager.getEvent(Button::Name::LEFT) == Button::Event::PRESSED) {
            display.drawText(60, 180, "exit left", 2, 0xf800);
            exit = Screen::Exit::LEFT;
        } else if (buttonManager.getEvent(Button::Name::RIGHT) == Button::Event::PRESSED) {
            display.drawText(60, 180, "exit right", 2, 0xf800);
            exit = Screen::Exit::RIGHT;
        }

        TimeFields tf = clock.getTimeFields();
        if (lastSecond == tf.seconds) return exit;
        lastSecond = tf.seconds;

        char timeString[64];
        const char* formatString = "%s\n  %i:%02i:%02i %s\n  %02i %s %04i";
        // e.g. Monday
        // 24 Jan 1990
        // 10:25:37 am
        snprintf(timeString,
                 64,
                 formatString,
                 tf.weekdayString,
                 tf.hour12,
                 tf.minutes,
                 tf.seconds,
                 tf.isAm ? "am" : "pm",
                 tf.monthDay,
                 tf.monthString,
                 tf.year);

        display.fill(0xffff);
        display.drawText(20, 80, timeString, 2, 0x1234);

        if (clock.isSyncing()) display.drawText(5, 30, "syncing", 2, 0xf800);

        switch (clock.getState()) {
            case Clock::State::MANUAL: {
                display.drawText(5, 5, "state: MANUAL", 2, 0xf800);
            } break;
            case Clock::State::UNSET: {
                display.drawText(5, 5, "state: UNSET", 2, 0xf800);
            } break;
            case Clock::State::SYNCED: {
                display.drawText(5, 5, "state: SYNCED", 2, 0x07e0);
            } break;
        }

        display.render();
    }
    return exit;
}