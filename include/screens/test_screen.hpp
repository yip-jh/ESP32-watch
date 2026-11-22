#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "display/display.hpp"

class TestScreen : public Screen {
private:
    void onFocus() override;
    void onUnfocus() override;

public:
    TestScreen(Stream& s, ButtonManager& bm, Display& d) : Screen {s, bm, d} {}

    Screen::Exit update() override;
};