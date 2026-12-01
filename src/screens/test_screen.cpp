#include "screens/test_screen.hpp"

#include "display/display.hpp"
#include "display/palette.hpp"
#include "display/fonts.hpp"

// ======== PRIVATE METHODS ========

void TestScreen::draw() {
    display.fillScreen(palette::white);

    display.setFont(font::obel_7pt);
    display.print("top\nleft", 1, palette::red, Position::BOTTOM_RIGHT, {60, 60}, TextAlign::LEFT);     // top left
    display.print("top\nright", 2, palette::blue, Position::BOTTOM_LEFT, {60, 60}, TextAlign::RIGHT);   // top right
    display.print("bottom\nleft", 1, palette::green, Position::TOP_RIGHT, {60, 60}, TextAlign::LEFT);   // bottom left
    display.print("bottom\nright", 2, palette::orange, Position::TOP_LEFT, {60, 60}, TextAlign::RIGHT); // bottom right

    display.setFont(font::obel_7pt, true);
    const char* longText1 = "The quick brown\n"
                            "fox jumped over\n"
                            "the lazy dog.";

    display.print(longText1, 1, palette::red, Position::TOP_LEFT, {120, 120}, TextAlign::RIGHT);

    display.setFont(font::obel_7pt, false, true);
    const char* longText2 = "Lorem ipsum\n"
                            "dolor sit amet,\n"
                            "consectetur\n"
                            "adipiscing\n"
                            "elit, sed\n"
                            "do eiusmod\n"
                            "tempor\n"
                            "incididunt\n"
                            "ut labore";

    display.print(longText2, 1, palette::blue, Position::TOP_RIGHT, {120, 120}, TextAlign::CENTER);

    display.setFont(font::obel_36pt, true, true);
    display.print("BIG", 1, palette::black, Position::BOTTOM_RIGHT, {240, 240}, TextAlign::RIGHT);

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit TestScreen::update() {
    leftButton.updateFrom(buttonManager);
    rightButton.updateFrom(buttonManager);

    if (buttonManager.isClicked(config::ButtonName::LEFT) || leftButton.isRepeated())
        Serial.println("left press");
    else if (buttonManager.isClicked(config::ButtonName::RIGHT) || rightButton.isRepeated())
        Serial.println("right press");

    draw();
    return Screen::Exit::NONE;
}
