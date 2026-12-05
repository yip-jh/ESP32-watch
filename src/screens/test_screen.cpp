#include "screens/test_screen.hpp"

void TestScreen::onFocus() {
    init = true;
}

Screen::Request TestScreen::update() {
    auto exit = Screen::Request::NONE;
    if (focused) {
        if (buttonManager.isClicked(config::ButtonName::LEFT))
            exit = Screen::Request::EXIT_LEFT;
        else if (buttonManager.isClicked(config::ButtonName::RIGHT))
            exit = Screen::Request::EXIT_RIGHT;
    }
    return exit;
}

void TestScreen::draw() {
    if (init) {
        init = false;
        view.init();
    } else {
        view.update();
    }
}