#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "display/display.hpp"
#include "programs/stopwatch.hpp"

/// Stopwatch screen.
/// Controls:
/// - Click left/right: exit
/// - Hold center: enter stopwatch, then:
///     - Press left: start/stop stopwatch
///     - Hold left: reset stopwatch
///     - Press right: lap
///     - Hold center: leave stopwatch
class StopwatchScreen : public Screen {
private:
    Stopwatch& stopwatch;

    bool entered {false};

    size_t lapsOnScreen {10}; ///< How many laps fit on the screen
    size_t excluded {0};      ///< How many entries off the top to display

    void onFocus() override;
    void onUnfocus() override;

    void draw();

public:
    StopwatchScreen(Stream& s, ButtonManager& bm, Display& d, Stopwatch& sw) : Screen {s, bm, d}, stopwatch {sw} {}

    Screen::Exit update() override;
};
