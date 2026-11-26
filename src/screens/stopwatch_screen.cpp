#include "screens/stopwatch_screen.hpp"

#include "display/palette.hpp"
#include "programs/stopwatch.hpp"

#include <cstdio>

// ======== PRIVATE METHODS ========

void StopwatchScreen::onFocus() {
    entered  = false;
    excluded = 0;
    stream.println("stopwatch screen entered");
}

void StopwatchScreen::onUnfocus() {
    stream.println("stopwatch screen exited");
}

// ======== PRIVATE DISPLAY METHODS ========

void StopwatchScreen::draw() {
    display.fillScreen(palette::white);

    display.drawText(66, 10, "STOPWATCH", 2, palette::black);
    if (entered)
        display.drawText(102, 32, "active", 1, palette::red);

    const Duration duration {stopwatch.getTime()};
    char text[32];
    snprintf(text,
             sizeof(text),
             "%02u:%02u:%02u.%03u",
             static_cast<unsigned>(duration.h),
             static_cast<unsigned>(duration.m),
             static_cast<unsigned>(duration.s),
             static_cast<unsigned>(duration.ms));

    display.drawText(
        12, 108, text, 3, (stopwatch.getState() == Stopwatch::State::CAPPED) ? palette::red : palette::black);

    const auto& laps = stopwatch.getLaps();

    const size_t lapCount = stopwatch.getLapCount();

    // Laps on screen:
    // if all laps can fit on screen, use lapCount
    // else if lapCount is odd and nothing is excluded, print one less so it appears on the left
    // else print all slots
    size_t lapsOnScreen = (lapCount <= lapSlots)                 ? lapCount
                          : (lapCount % 2 == 1 && excluded == 0) ? lapSlots - 1
                                                                 : lapSlots;

    size_t start = (lapCount <= lapsOnScreen) ? 0 : lapCount - lapsOnScreen - excluded;
    size_t end   = lapCount - excluded; ///< Exclusive

    for (size_t i = start, screenIndex = 0; i < end; ++i, ++screenIndex) {
        const Duration lapDuration {laps[i].duration};
        char lapText[32];
        snprintf(lapText,
                 sizeof(lapText),
                 "%u %02u:%02u:%02u.%03u",
                 static_cast<unsigned>(laps[i].number),
                 static_cast<unsigned>(lapDuration.h),
                 static_cast<unsigned>(lapDuration.m),
                 static_cast<unsigned>(lapDuration.s),
                 static_cast<unsigned>(lapDuration.ms));
        int x_base    = 15;
        int y_base    = 145;
        int x_spacing = 120;
        int y_spacing = 15;
        const int x   = x_base + (screenIndex % 2) * x_spacing;
        const int y   = y_base + (screenIndex / 2) * y_spacing;
        display.drawText(x, y, lapText, 1, palette::black);
    }

    if (entered) {
        const bool running {stopwatch.getState() == Stopwatch::State::RUNNING};
        display.drawText(5, 220, running ? "stop/reset" : "start/reset", 1, palette::black);
        display.drawText(108, 220, "exit", 1, palette::black);
        display.drawText(200, 220, running ? "lap" : "scroll", 1, palette::black);
    } else {
        display.drawText(105, 220, "enter", 1, palette::black);
    }

    display.render();
}

// ======== PUBLIC METHODS ========

/// Controls:
Screen::Exit StopwatchScreen::update() {
    auto exit = Screen::Exit::NONE;
    if (!focused)
        return exit;

    // Get button events used
    const bool leftClicked   = buttonManager.getEvent(Button::Name::LEFT) == Button::Event::CLICKED;
    const bool leftPressed   = buttonManager.getEvent(Button::Name::LEFT) == Button::Event::PRESSED;
    const bool leftHeld      = buttonManager.getEvent(Button::Name::LEFT) == Button::Event::HELD;
    const bool rightClicked  = buttonManager.getEvent(Button::Name::RIGHT) == Button::Event::CLICKED;
    const bool rightPressed  = buttonManager.getEvent(Button::Name::RIGHT) == Button::Event::PRESSED;
    const bool centerClicked = buttonManager.getEvent(Button::Name::CENTER) == Button::Event::CLICKED;

    stopwatch.update();

    // Center press released: start/stop
    if (!entered) {
        if (leftClicked)
            exit = Screen::Exit::LEFT;
        else if (rightClicked)
            exit = Screen::Exit::RIGHT;
        else if (centerClicked)
            entered = true;
    }

    // Stopwatch active
    else {
        bool running = stopwatch.getState() == Stopwatch::State::RUNNING;

        if (leftHeld) {
            stopwatch.reset();
            excluded = 0;
        } else {
            if (leftPressed)
                stopwatch.press();
            if (rightPressed) {
                if (running)
                    stopwatch.lap();
                else {
                    size_t lapCount = stopwatch.getLapCount();
                    // First exclusion only: exclude 1 if odd
                    if (excluded == 0 && lapCount % 2 == 1)
                        excluded += 1;
                    else
                        excluded += 2;

                    // Wrap: if lapCount - excluded < lapSlots, excluded = 0
                    // Rearrange to avoid unsigned underflow on lapCount
                    if (lapCount < excluded + lapSlots)
                        excluded = 0;
                }
            }
        }
        if (centerClicked)
            entered = false;

        if (running)
            excluded = 0;
    }

    draw();
    return exit;
}
