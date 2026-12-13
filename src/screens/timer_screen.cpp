#include "screens/timer_screen.hpp"

// ======== PRIVATE METHODS ========

void TimerScreen::onFocus() {
    init  = true;
    state = State::NOT_ENTERED;
}

void TimerScreen::onUnfocus() {
    state = State::NOT_ENTERED;
}

void TimerScreen::adjustField(int direction) {
    uint8_t& value = (adjustmentField == Field::HOURS)     ? localDuration.h
                     : (adjustmentField == Field::MINUTES) ? localDuration.m
                                                           : localDuration.s;
    const int max  = (adjustmentField == Field::HOURS) ? config::TIMER_MAX_HOURS : 60;
    value          = static_cast<uint8_t>((value + direction + max) % max);
}

// ======== PUBLIC METHODS ========

Screen::Request TimerScreen::update() {
    leftRepeater.updateFrom(buttonManager);
    rightRepeater.updateFrom(buttonManager);

    // If not focused and ended, overlay TIMER DONE popup
    const bool ended   = timer.getState() == Timer::State::ENDED;
    const bool overlay = !focused && (ended);
    if (overlay)
        return Screen::Request::OVERLAY;

    Screen::Request request {Screen::Request::NONE};
    if (!focused)
        return request;

    // Get button events/states
    const bool leftPressed   = buttonManager.isPressed(config::ButtonName::LEFT);
    const bool leftHeld      = buttonManager.isHeld(config::ButtonName::LEFT);
    const bool centerPressed = buttonManager.isPressed(config::ButtonName::CENTER);
    const bool centerHeld    = buttonManager.isHeld(config::ButtonName::CENTER);
    const bool rightPressed  = buttonManager.isPressed(config::ButtonName::RIGHT);
    const bool rightClicked  = buttonManager.isClicked(config::ButtonName::RIGHT);
    const bool rightHeld     = buttonManager.isHeld(config::ButtonName::RIGHT);

    const bool leftAndRightHolding =
        buttonManager.isHolding(config::ButtonName::LEFT) && buttonManager.isHolding(config::ButtonName::RIGHT);

    switch (state) {
        case State::NOT_ENTERED: {
            if (leftPressed)
                request = Screen::Request::EXIT_LEFT;
            else if (rightPressed)
                request = Screen::Request::EXIT_RIGHT;
            else if (centerPressed) {
                if (ended)
                    timer.reset();
                else
                    state = State::ENTERED;
            }
        } break;

        case State::ENTERED: {
            if (centerPressed)
                // exit
                state = State::NOT_ENTERED;
            else if (leftHeld)
                timer.reset();
            else if (rightHeld)
                timer.set(Duration {}); // zero timer
            else if (rightClicked) {
                // set duration
                localDuration   = timer.getStartDuration();
                adjustmentField = Field::HOURS;
                state           = State::SETTING;
            } else if (leftPressed)
                timer.press();
        } break;

        case State::SETTING: {
            if (leftAndRightHolding)
                // Discard changes
                state = State::ENTERED;
            else if (centerHeld) {
                // Save changes
                timer.set(localDuration);
                state = State::ENTERED;
            } else {
                if (centerPressed)
                    adjustmentField = (adjustmentField == Field::HOURS)     ? Field::MINUTES
                                      : (adjustmentField == Field::MINUTES) ? Field::SECONDS
                                                                            : Field::HOURS;

                if (leftPressed || rightPressed)
                    adjustField(rightPressed ? 1 : -1);

                if (leftRepeater.isRepeated())
                    adjustField(-1);
                if (rightRepeater.isRepeated())
                    adjustField(1);
            }
        } break;
    }

    return request;
}

void TimerScreen::draw() {
    TimerView::Info info {};
    const Duration remaining = timer.getRemainingTime();
    info.time                = (state == State::SETTING) ? localDuration : remaining;
    info.remaining           = remaining;
    info.startDuration       = timer.getStartDuration();
    info.field               = adjustmentField;
    info.entered             = (state == State::ENTERED);
    info.setting             = (state == State::SETTING);
    info.running             = timer.getState() == Timer::State::RUNNING;
    info.ended               = timer.getState() == Timer::State::ENDED;
    info.overlay             = !focused;

    if (init && focused) {
        init = false;
        view.init(info);
    }
    view.update(info);
}
