#pragma once
#include "screens/screen.hpp"

class TestScreen : public Screen {
private:
    void onFocus() override {}
    void onUnfocus() override {}

    void draw();

public:
    TestScreen(ButtonManager& bm, Display& d) : Screen(bm, d) {}

    Exit update() override;
};
