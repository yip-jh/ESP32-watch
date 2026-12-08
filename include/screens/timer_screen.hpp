#pragma once
#include "screens/screen.hpp"
#include "button/repeater.hpp"
#include "views/timer_view.hpp"
#include "programs/timer.hpp"
#include "data/duration.hpp"
#include "other/config.hpp"

/// Timer screen.
/// - Unentered:
///     - Press left / press right: exit
///     - Press center: enter timer
/// - Entered:
///     - Press left: start/pause timer (reset/dismiss when ended)
///     - Hold left: reset timer
///     - Click right: enter setting mode
///     - Hold right: zero the timer
///     - Press center: leave timer
/// - Setting:
///     - Press center: change field
///     - Press left/right: decrease/increase field (hold to repeat)
///     - Hold center: save changes and exit
///     - Hold left and right together: discard changes and exit
class TimerScreen : public Screen {
public:
    using Field = TimerView::Field;

    enum class State {
        NOT_ENTERED,
        ENTERED,
        SETTING,
    };

private:
    Timer& timer;
    TimerView view;
    bool init {false};

    State state {State::NOT_ENTERED};
    Field adjustmentField {Field::HOURS};
    Duration localDuration {}; ///< Screen-stored duration for editing before setting

    Repeater leftRepeater {config::ButtonName::LEFT, config::REPEAT_INTERVAL_MS};
    Repeater rightRepeater {config::ButtonName::RIGHT, config::REPEAT_INTERVAL_MS};

    void onFocus() override;
    void onUnfocus() override;

    void adjustField(int direction);

public:
    TimerScreen(ButtonManager& bm, Framebuffer& fb, Timer& t) : Screen {bm}, timer {t}, view {fb} {}

    Request update() override;
    void draw() override;
};
