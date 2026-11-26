#include "screens/test_screen.hpp"

// ======== PRIVATE METHODS ========

void TestScreen::onFocus() {
    stream.println("test screen entered");
}

void TestScreen::onUnfocus() {
    stream.println("test screen exited");
}

// ======== PUBLIC METHODS ========

Screen::Exit TestScreen::update() {
    Screen::Exit exit = Screen::Exit::NONE;
    if (focused) {
        display.fillScreen(0x0000);
        display.drawText(0, 0, "hello", 1, 0xf800);
        display.drawText(239, 0, "hello", 1, 0xf800);
        display.drawText(0, 239, "hello", 1, 0xf800);
        display.drawText(239, 239, "hello", 1, 0xf800);
        display.drawText(120, 120, "hello\nworld", 1, 0xf800);
        display.render();

        if (buttonManager.getEvent(Button::Name::LEFT) == Button::Event::CLICKED)
            exit = Screen::Exit::LEFT;
        else if (buttonManager.getEvent(Button::Name::RIGHT) == Button::Event::CLICKED)
            exit = Screen::Exit::RIGHT;
    }
    return exit;
}
