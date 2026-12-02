#include "screens/test_screen.hpp"

#include "display/display.hpp"
#include "display/palette.hpp"
#include "fonts/fonts.hpp"

// ======== PRIVATE METHODS ========

void TestScreen::draw() {
    display.fillScreen(palette::white);

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit TestScreen::update() {
    leftButton.updateFrom(buttonManager);
    rightButton.updateFrom(buttonManager);

    auto exit = Screen::Exit::NONE;

    if (buttonManager.isClicked(config::ButtonName::LEFT))
        exit = Screen::Exit::LEFT;
    else if (buttonManager.isClicked(config::ButtonName::RIGHT))
        exit = Screen::Exit::RIGHT;

    draw();
    return exit;
}
