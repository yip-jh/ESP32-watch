#include "screens/test_screen.hpp"

#include "display/palette.hpp"

// ======== PRIVATE METHODS ========

void TestScreen::draw() {
    display.fillScreen(palette::white);

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit TestScreen::update() {
    draw();
    return Screen::Exit::NONE;
}
