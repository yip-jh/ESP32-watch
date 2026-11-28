#include "screens/test_screen.hpp"

#include "display/palette.hpp"

// ======== PRIVATE METHODS ========

void TestScreen::draw() {
    display.fillScreen(palette::white);

    display.print("top\nleft", {60, 60}, Anchor::BOTTOM_RIGHT, Alignment::LEFT, 1, palette::red);     // top left
    display.print("top\nright", {60, 60}, Anchor::BOTTOM_LEFT, Alignment::RIGHT, 1, palette::blue);   // top right
    display.print("bottom\nleft", {60, 60}, Anchor::TOP_RIGHT, Alignment::LEFT, 1, palette::green);   // bottom left
    display.print("bottom\nright", {60, 60}, Anchor::TOP_LEFT, Alignment::RIGHT, 1, palette::orange); // bottom right

    const char* longText1 = "The quick brown\n"
                            "fox jumped over\n"
                            "the lazy dog.";

    display.print(longText1, {120, 120}, Anchor::TOP_LEFT, Alignment::RIGHT, 1, palette::red);

    const char* longText2 = "Lorem ipsum\n"
                            "dolor sit amet,\n"
                            "consectetur\n"
                            "adipiscing\n"
                            "elit, sed\n"
                            "do eiusmod\n"
                            "tempor\n"
                            "incididunt\n"
                            "ut labore";

    display.print(longText2, {120, 120}, Anchor::TOP_RIGHT, Alignment::CENTER, 1, palette::blue);

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit TestScreen::update() {
    draw();
    return Screen::Exit::NONE;
}
