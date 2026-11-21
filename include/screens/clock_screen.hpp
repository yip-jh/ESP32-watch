#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "display/display.hpp"
#include "programs/clock.hpp"

class ClockScreen : public Screen {
private:
    Clock& clock;

public:
    ClockScreen(ButtonManager& bm, Display& d, Clock& c) : Screen {bm, d}, clock {c} {}

    void focus() override;
    void unfocus() override;
    Screen::Exit update() override;
};