#include "screens/stopwatch_screen.hpp"

// ======== PRIVATE METHODS ========

void StopwatchScreen::onFocus() {
    init     = true;
    entered  = false;
    excluded = 0;
}

void StopwatchScreen::onUnfocus() {}

// ======== PUBLIC METHODS ========

Screen::Request StopwatchScreen::update() {
    Screen::Request request {Screen::Request::NONE};
    if (!focused)
        return request;

    // Get button events used
    const bool leftPressed   = buttonManager.isPressed(config::ButtonName::LEFT);
    const bool leftHeld      = buttonManager.isHeld(config::ButtonName::LEFT);
    const bool rightPressed  = buttonManager.isPressed(config::ButtonName::RIGHT);
    const bool centerPressed = buttonManager.isPressed(config::ButtonName::CENTER);

    // Not entered: exit with left/right, enter with center
    if (!entered) {
        if (leftPressed)
            request = Screen::Request::EXIT_LEFT;
        else if (rightPressed)
            request = Screen::Request::EXIT_RIGHT;
        else if (centerPressed)
            entered = true;
    }

    // Stopwatch active
    else {
        const bool running = stopwatch.getState() == Stopwatch::State::RUNNING;

        if (leftHeld) {
            stopwatch.reset();
            excluded = 0;
        } else {
            if (leftPressed)
                stopwatch.press();
            if (rightPressed) {
                if (running)
                    stopwatch.lap();
                else { // Scroll
                    const size_t lapCount = stopwatch.getLapCount();
                    // First exclusion only: exclude 1 if odd
                    if (excluded == 0 && lapCount % 2 == 1)
                        excluded += 1;
                    else
                        excluded += 2;

                    // Wrap: if lapCount - excluded < lapSlots, all can fit on screen
                    // no need to exclude
                    if (lapCount < excluded + StopwatchView::lapSlots)
                        excluded = 0;
                }
            }
        }
        if (centerPressed)
            entered = false;

        if (running)
            excluded = 0;
    }

    return request;
}

void StopwatchScreen::draw() {
    StopwatchView::Info state {};
    state.time     = stopwatch.getTime();
    state.laps     = &stopwatch.getLaps();
    state.lapCount = stopwatch.getLapCount();
    state.excluded = excluded;
    state.entered  = entered;
    state.running  = stopwatch.getState() == Stopwatch::State::RUNNING;
    state.capped   = stopwatch.getState() == Stopwatch::State::CAPPED;

    if (init) {
        init = false;
        view.init(state);
    }
    view.update(state);
}
