#pragma once
#include "screens/screen.hpp"
#include "views/test_view.hpp"
#include "button/repeater.hpp"

class TestScreen : public Screen {
private:
    void onFocus() override;
    void onUnfocus() override {}

    TestView view;
    bool init {false};

public:
    TestScreen(ButtonManager& bm, Framebuffer& fb) : Screen(bm), view(fb) {}

    Request update() override;

    void draw() override;
};
