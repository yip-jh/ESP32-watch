#pragma once
#include "screens/screen.hpp"
#include "views/test_view.hpp"
#include "button/repeater.hpp"
#include "other/config.hpp"

class TestScreen : public Screen {
private:
    void onFocus() override;
    void onUnfocus() override {}

    TestView view;

public:
    TestScreen(ButtonManager& bm, Display& d) : Screen(bm), view(d) {}

    Exit update() override;
};
