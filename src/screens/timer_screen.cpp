#include "screens/timer_screen.hpp"

#include "display/palette.hpp"

#include <cstdio>

// ======== PRIVATE METHODS ========

void TimerScreen::onFocus() {
    state = State::NOT_ENTERED;
    stream.println("timer screen entered");
}

void TimerScreen::onUnfocus() {
    state = State::NOT_ENTERED;
    stream.println("timer screen exited");
}

// ======== PRIVATE DISPLAY METHODS ========

void TimerScreen::draw() {
    display.fillScreen(palette::white);

    display.drawText(90, 10, "TIMER", 2, palette::black);
    if (state == State::ENTERED)
        display.drawText(102, 32, "active", 1, palette::red);
    else if (state == State::SETTING)
        display.drawText(99, 32, "setting", 1, palette::red);

    const Duration durationToDisplay {(state == State::SETTING) ? localDuration : timer.getRemainingTime()};
    const uint16_t durationColor {
        (state != State::SETTING && timer.getState() == Timer::State::ENDED) ? palette::red : palette::black};

    auto colorFor = [&](AdjustmentField field) -> uint16_t {
        return (state == State::SETTING && adjustmentField == field) ? palette::red : durationColor;
    };

    char buf[8];
    snprintf(buf, sizeof(buf), "%02u", static_cast<unsigned>(durationToDisplay.h));
    display.drawText(12, 108, buf, 3, colorFor(HOURS));
    display.drawText(48, 108, ":", 3, durationColor);

    snprintf(buf, sizeof(buf), "%02u", static_cast<unsigned>(durationToDisplay.m));
    display.drawText(66, 108, buf, 3, colorFor(MINUTES));
    display.drawText(102, 108, ":", 3, durationColor);

    snprintf(buf, sizeof(buf), "%02u", static_cast<unsigned>(durationToDisplay.s));
    display.drawText(120, 108, buf, 3, colorFor(SECONDS));
    display.drawText(156, 108, ".", 3, durationColor);

    snprintf(buf, sizeof(buf), "%03u", static_cast<unsigned>(durationToDisplay.ms));
    display.drawText(174, 108, buf, 3, durationColor);

    switch (state) {
        case State::NOT_ENTERED: display.drawText(105, 220, "enter", 1, palette::black); break;

        case State::ENTERED:
            display.drawText(5, 220, "start/reset", 1, palette::black);
            display.drawText(108, 220, "exit", 1, palette::black);
            display.drawText(217, 220, "set", 1, palette::black);
            break;

        case State::SETTING:
            display.drawText(5, 220, "decrease", 1, palette::black);
            display.drawText(80, 220, "change field\napply", 1, palette::black);
            display.drawText(180, 220, "increase", 1, palette::black);
            break;
    }

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit TimerScreen::update() {
    auto exit = Screen::Exit::NONE;
    if (!focused)
        return exit;

    // Get button events/states
    const bool leftPressed   = buttonManager.getEvent(Button::Name::LEFT) == Button::Event::PRESSED;
    const bool leftHeld      = buttonManager.getEvent(Button::Name::LEFT) == Button::Event::HELD;
    const bool centerPressed = buttonManager.getEvent(Button::Name::CENTER) == Button::Event::PRESSED;
    const bool centerHeld    = buttonManager.getEvent(Button::Name::CENTER) == Button::Event::HELD;
    const bool rightPressed  = buttonManager.getEvent(Button::Name::RIGHT) == Button::Event::PRESSED;

    const bool leftAndRightHolding = (buttonManager.getState(Button::Name::LEFT) == Button::State::HOLDING) &&
                                     (buttonManager.getState(Button::Name::RIGHT) == Button::State::HOLDING);

    switch (state) {
        case State::NOT_ENTERED: {
            if (leftPressed)
                exit = Screen::Exit::LEFT;
            else if (rightPressed)
                exit = Screen::Exit::RIGHT;
            else if (centerPressed)
                state = State::ENTERED;
        } break;

        case State::ENTERED: {
            if (centerPressed)
                state = State::NOT_ENTERED;
            else if (leftHeld)
                timer.reset();
            else if (rightPressed) {
                localDuration   = timer.getStartDuration();
                adjustmentField = HOURS;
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
                // Adjust fields
                if (centerPressed)
                    adjustmentField = (adjustmentField == HOURS)     ? MINUTES
                                      : (adjustmentField == MINUTES) ? SECONDS
                                                                     : HOURS;

                if (leftPressed || rightPressed) {
                    const bool increase = rightPressed;

                    uint8_t& field = (adjustmentField == HOURS)     ? localDuration.h
                                     : (adjustmentField == MINUTES) ? localDuration.m
                                                                    : localDuration.s;

                    uint8_t maxValue = (adjustmentField == HOURS) ? 24 : 60;
                    if (increase)
                        field = (field + 1) % maxValue;
                    else // decrease
                        field = (field == 0) ? maxValue - 1 : field - 1;
                }
            }
        } break;
    }

    draw();
    return exit;
}
