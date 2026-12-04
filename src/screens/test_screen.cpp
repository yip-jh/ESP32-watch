#include "screens/test_screen.hpp"

void TestScreen::onFocus() {
    view.init();
}

Screen::Exit TestScreen::update() {
    auto exit = Screen::Exit::NONE;

    if (buttonManager.isClicked(config::ButtonName::LEFT))
        exit = Screen::Exit::LEFT;
    else if (buttonManager.isClicked(config::ButtonName::RIGHT))
        exit = Screen::Exit::RIGHT;

    view.draw();

    return exit;
}
