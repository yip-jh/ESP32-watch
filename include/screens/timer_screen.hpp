#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "display/display.hpp"
#include "programs/timer.hpp"
#include "data/duration.hpp"

/// Timer screen.
/// - Normal state:
///    - Left/right press: exit
///    - Center press: enter timer
/// - Timer entered:
///    - Left press: start/stop timer
///    - Hold left: reset timer
///    - Press right: enter timer edit mode
///    - Center press: exit timer
/// - Timer edit mode:
///    - Center press: change field
///    - Left press: decrease field
///    - Right press: increase field
///    - Center hold: save changes and exit
///    - Hold left and right: discard changes and exit
class TimerScreen : public Screen {
private:
    enum class State {
        NOT_ENTERED,
        ENTERED,
        SETTING,
    };
    State state {State::NOT_ENTERED};

    enum AdjustmentField { HOURS, MINUTES, SECONDS };

    AdjustmentField adjustmentField {}; ///< Field being adjusted. Set on entry to SETTING

    Timer& timer;
    Duration localDuration {}; ///< Screen-stored duration for editing before setting

    void onFocus() override;
    void onUnfocus() override;

    void draw();

public:
    TimerScreen(Stream& s, ButtonManager& bm, Display& d, Timer& t) : Screen {s, bm, d}, timer {t} {}

    Screen::Exit update() override;
};
