#pragma once
#include "screens/screen.hpp"
#include "views/stopwatch_view.hpp"
#include "programs/stopwatch.hpp"
#include "data/duration.hpp"
#include "other/config.hpp"

/// Stopwatch screen.
/// Controls:
/// - Unentered:
///     - Press left / press right: exit
///     - Press center: enter stopwatch
/// - Entered:
///     - Press left: start/stop stopwatch
///     - Hold left: reset stopwatch
///     - Press right: lap (running) / scroll laps (stopped)
///     - Press center: leave stopwatch
class StopwatchScreen : public Screen {
private:
    Stopwatch& stopwatch;
    StopwatchView view;
    bool init {false};

    bool entered {false};
    size_t excluded {0}; ///< How many entries off the top to display when scrolling

    void onFocus() override;
    void onUnfocus() override;

public:
    StopwatchScreen(ButtonManager& bm, Framebuffer& fb, Stopwatch& sw) : Screen {bm}, stopwatch {sw}, view {fb} {}

    Request update() override;
    void draw() override;
};
