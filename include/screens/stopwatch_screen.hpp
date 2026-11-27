#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "display/display.hpp"
#include "programs/stopwatch.hpp"

/// Stopwatch screen.
/// Controls:
/// - Unentered:
///     - Press left / press right: exit
///     - Press center: enter stopwatch
/// - Entered:
///     - Press left: start/stop stopwatch
///     - Hold left: reset stopwatch
///     - Press right: lap
///     - Press center: leave stopwatch
class StopwatchScreen : public Screen {
private:
    Stopwatch& stopwatch;

    bool entered {false};

    size_t lapSlots {10}; ///< How many laps can fit on the screen
    size_t excluded {0};  ///< How many entries off the top to display

    void onFocus() override;
    void onUnfocus() override;

    void draw();

public:
    StopwatchScreen(Stream& s, ButtonManager& bm, Display& d, Stopwatch& sw) : Screen {s, bm, d}, stopwatch {sw} {}

    Screen::Exit update() override;
};
