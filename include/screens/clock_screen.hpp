#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "display/display.hpp"
#include "programs/clock.hpp"

class ClockScreen : public Screen {
private:
    Clock& clock;

    void onFocus() override;
    void onUnfocus() override;

public:
    ClockScreen(ButtonManager& bm, Display& d, Clock& c) : Screen {bm, d}, clock {c} {}

    Screen::Exit update() override;
};