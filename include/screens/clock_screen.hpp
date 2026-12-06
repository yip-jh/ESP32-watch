#pragma once
#include "screens/screen.hpp"
#include "button/repeater.hpp"
#include "views/clock_view.hpp"
#include "programs/clock.hpp"
#include "data/time_fields.hpp"
#include "other/config.hpp"

/// Modern greyscale digital clock face (framework demo).
/// Controls:
/// - When focused and not adjusting:
///     - press left/right to change screen.
///     - click middle button to request time sync/cancel sync.
///     - hold middle button to enter adjustment mode.
/// - In adjustment mode:
///     - click middle button to cycle through fields.
///     - press left/right buttons to decrease/increase the selected field.
///     - hold left/right buttons to repeat decrease/increase the selected field.
///     - hold middle button to save changes and exit.
///     - hold left and right buttons together to discard changes and exit.
class ClockScreen : public Screen {
public:
    using Field = ClockView::Field;

private:
    Clock& clock;
    ClockView view;
    bool init {false};

    bool adjusting {false};
    TimeFields tf {};      ///< Last fetched time, stored for use during adjustment
    int savedMonthDay {1}; ///< Saved monthDay value for restoring after capping when adjusting time

    Field adjustmentField {Field::HOURS}; ///< Field being adjusted
    bool use24hr {config::DEFAULT_USE_24HR};
    bool syncRequested {false}; ///< Whether this screen started the sync currently in progress

    Repeater leftRepeater {config::ButtonName::LEFT, config::REPEAT_INTERVAL_MS};
    Repeater rightRepeater {config::ButtonName::RIGHT, config::REPEAT_INTERVAL_MS};

    void onFocus() override;
    void onUnfocus() override;

    void adjust();
    void adjustField(int direction);

public:
    ClockScreen(ButtonManager& bm, Framebuffer& fb, Clock& c) : Screen {bm}, clock {c}, view {fb} {}

    Request update() override;
    void draw() override;
};
