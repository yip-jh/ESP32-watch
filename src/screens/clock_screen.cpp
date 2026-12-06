#include "screens/clock_screen.hpp"

// ======== HELPERS ========

static int daysInMonth(const int month, const int year) {
    switch (month) {
        case 2: {
            const bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            return isLeapYear ? 29 : 28;
        }
        case 4:
        case 6:
        case 9:
        case 11: return 30;
        default: return 31;
    }
}

// ======== PRIVATE METHODS ========

void ClockScreen::onFocus() {
    init      = true;
    adjusting = false;
    tf        = clock.getTimeFields();
}

void ClockScreen::onUnfocus() {
    adjusting = false;
}

void ClockScreen::adjust() {
    // Center click: change field
    if (buttonManager.isClicked(config::ButtonName::CENTER)) {
        adjustmentField = (adjustmentField == Field::HOURS)      ? Field::MINUTES
                          : (adjustmentField == Field::MINUTES)  ? Field::SECONDS
                          : (adjustmentField == Field::SECONDS)  ? Field::USE_24HR
                          : (adjustmentField == Field::USE_24HR) ? Field::MONTHDAY
                          : (adjustmentField == Field::MONTHDAY) ? Field::MONTH
                          : (adjustmentField == Field::MONTH)    ? Field::YEAR
                                                                 : Field::HOURS;
    }

    // Left/right press: adjust field
    if (buttonManager.isPressed(config::ButtonName::LEFT) || buttonManager.isPressed(config::ButtonName::RIGHT)) {
        if (adjustmentField == Field::USE_24HR)
            use24hr = !use24hr;
        else
            adjustField(buttonManager.isPressed(config::ButtonName::RIGHT) ? 1 : -1);
    }

    // Left/right hold: repeat field adjustment
    if (adjustmentField != Field::USE_24HR) {
        if (leftRepeater.isRepeated())
            adjustField(-1);
        if (rightRepeater.isRepeated())
            adjustField(1);
    }

    // Center hold: save changes and exit adjustment mode
    if (buttonManager.isHeld(config::ButtonName::CENTER)) {
        clock.setTime(tf);
        syncRequested = false;
        adjusting     = false;
    }

    // Left+right hold: discard changes and exit adjustment mode
    else if (buttonManager.isHolding(config::ButtonName::LEFT) && buttonManager.isHolding(config::ButtonName::RIGHT))
        adjusting = false;
}

void ClockScreen::adjustField(int change) {
    int& value = (adjustmentField == Field::SECONDS)    ? tf.seconds
                 : (adjustmentField == Field::MINUTES)  ? tf.minutes
                 : (adjustmentField == Field::HOURS)    ? tf.hour24
                 : (adjustmentField == Field::MONTHDAY) ? tf.monthDay
                 : (adjustmentField == Field::MONTH)    ? tf.month
                                                        : tf.year;

    value += change;

    // Hours/minutes/seconds: wrap
    if (adjustmentField == Field::SECONDS || adjustmentField == Field::MINUTES)
        value = (value < 0) ? 59 : (value > 59) ? 0 : value;
    else if (adjustmentField == Field::HOURS)
        value = (value < 0) ? 23 : (value > 23) ? 0 : value;
    else if (adjustmentField == Field::MONTHDAY) {
        // monthDay: wrap with awareness of current month
        const int max = daysInMonth(tf.month, tf.year);
        value         = (value < 1) ? max : (value > max) ? 1 : value;
        savedMonthDay = value;
    } else {
        // month/year: first wrap raw month/year value
        if (adjustmentField == Field::MONTH)
            value = (value < 1) ? 12 : (value > 12) ? 1 : value;
        else
            value = (value < 1970) ? config::MAX_YEAR : (value > config::MAX_YEAR) ? 1970 : value;

        // then handle invalidation of monthDay
        tf.monthDay   = savedMonthDay; // restore saved uncapped monthDay first
        const int max = daysInMonth(tf.month, tf.year);
        if (tf.monthDay > max)
            tf.monthDay = max; // then cap again
    }
}

// ======== PUBLIC METHODS ========

Screen::Request ClockScreen::update() {
    leftRepeater.updateFrom(buttonManager);
    rightRepeater.updateFrom(buttonManager);

    Screen::Request request {Screen::Request::NONE};
    if (!focused)
        return request;

    // Normal mode
    if (!adjusting) {
        tf = clock.getTimeFields(); // update time

        if (syncRequested && !clock.isSyncing())
            syncRequested = false;

        // Center button clicked: request time sync
        if (buttonManager.isClicked(config::ButtonName::CENTER)) {
            if (!syncRequested) {
                clock.requestSync();
                syncRequested = true;
            } else {
                clock.cancelSync();
                syncRequested = false;
            }
        }

        // Center button held: cancel sync and enter adjusting mode
        if (buttonManager.isHeld(config::ButtonName::CENTER)) {
            if (syncRequested) {
                clock.cancelSync();
                syncRequested = false;
            }
            adjustmentField = ClockView::Field::HOURS;
            savedMonthDay   = tf.monthDay;
            adjusting       = true;
        }

        // Left/right: exit
        if (buttonManager.isPressed(config::ButtonName::LEFT))
            request = Screen::Request::EXIT_LEFT;
        else if (buttonManager.isPressed(config::ButtonName::RIGHT))
            request = Screen::Request::EXIT_RIGHT;
    }

    // Adjustment mode
    else
        adjust();

    return request;
}

void ClockScreen::draw() {
    ClockView::Info state {};
    state.time      = tf;
    state.field     = adjustmentField;
    state.use24hr   = use24hr;
    state.adjusting = adjusting;
    state.syncing   = syncRequested && clock.isSyncing();

    if (init) {
        init = false;
        view.init(state);
    }
    view.update(state);
}
