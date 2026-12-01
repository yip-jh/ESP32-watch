#pragma once
#include "screens/screen.hpp"
#include "button/repeater.hpp"
#include "other/config.hpp"

class TestScreen : public Screen {
private:
    void onFocus() override {};
    void onUnfocus() override {};
    void draw();

    Repeater leftButton;
    Repeater rightButton;

public:
    TestScreen(ButtonManager& bm, Display& d) :
        Screen(bm, d),
        leftButton {config::ButtonName::LEFT, 500},
        rightButton {config::ButtonName::RIGHT, 500} {}

    Exit update() override;
};
