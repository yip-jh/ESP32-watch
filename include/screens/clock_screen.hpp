#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "config.hpp"
#include "data/time_fields.hpp"
#include "display/display.hpp"
#include "programs/clock.hpp"

/// Main time display, adjustment and sync screen.
/// Controls:
/// - When focused and not adjusting:
///     - press left/right to change screen.
///     - click middle button to request a time sync.
///     - hold middle button to enter adjustment mode.
/// - In adjustment mode:
///     - click middle button to cycle through fields.
///     - press left/right buttons to decrease/increase the selected field.
///     - hold middle button to save changes and exit.
///     - hold left and right buttons together to discard changes and exit.
class ClockScreen : public Screen {
private:
    enum AdjustmentField { HOURS, MINUTES, SECONDS, MONTHDAY, MONTH, YEAR, USE_24HR };

    Clock& clock;
    bool adjusting {false};
    TimeFields tf {};      ///< Last fetched time, stored for use during adjustment
    int savedMonthDay {1}; ///< Saved monthDay value for restoring after capping when adjusting time

    AdjustmentField adjustmentField {}; ///< Index of the field being adjusted. Set on entry
    bool use_24hr {config::DEFAULT_USE_24HR};
    bool syncRequested {false}; ///< Whether this screen started the sync currently in progress

    void onFocus() override;
    void onUnfocus() override;

    void draw();

public:
    ClockScreen(Stream& s, ButtonManager& bm, Display& d, Clock& c) : Screen {s, bm, d}, clock {c} {}

    Screen::Exit update() override;
};