#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "config.hpp"
#include "data/time_fields.hpp"
#include "display/display.hpp"
#include "programs/clock.hpp"

class ClockScreen : public Screen {
private:
    Clock& clock;
    bool adjusting {false};
    TimeFields tf; ///< Last fetched time, stored for use during adjustment

    static constexpr uint8_t fieldCount {6};

    uint8_t adjustingField {}; ///< Field being adjusted

    void onFocus() override;
    void onUnfocus() override;

    void draw();

public:
    ClockScreen(Stream& s, ButtonManager& bm, Display& d, Clock& c) : Screen {s, bm, d}, clock {c} {}

    Screen::Exit update() override;
};