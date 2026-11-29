#include "screens/test_screen.hpp"

#include "config.hpp"
#include "display/display.hpp"
#include "display/anchor.hpp"
#include "display/palette.hpp"
#include "display/fonts.hpp"

#include <algorithm>

namespace {
    int gridRows {8};
    int gridCols {8};
    bool adjustRows {true};
}

// ======== PRIVATE METHODS ========

void TestScreen::draw() {
    display.fillScreen(palette::white);

    display.setFont(font::obel_7pt);
    display.print("top\nleft", {{60, 60}, Anchor::Mode::BOTTOM_RIGHT}, Alignment::LEFT, 1, palette::red);   // top left
    display.print("top\nright", {{60, 60}, Anchor::Mode::BOTTOM_LEFT}, Alignment::RIGHT, 2, palette::blue); // top right
    display.print(
        "bottom\nleft", {{60, 60}, Anchor::Mode::TOP_RIGHT}, Alignment::LEFT, 1, palette::green); // bottom left
    display.print(
        "bottom\nright", {{60, 60}, Anchor::Mode::TOP_LEFT}, Alignment::RIGHT, 2, palette::orange); // bottom right

    display.setFont(font::obel_7pt, true);
    const char* longText1 = "The quick brown\n"
                            "fox jumped over\n"
                            "the lazy dog.";

    display.print(longText1, {{120, 120}, Anchor::Mode::TOP_LEFT}, Alignment::RIGHT, 1, palette::red);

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

    display.print(longText2, {{120, 120}, Anchor::Mode::TOP_RIGHT}, Alignment::CENTER, 1, palette::blue);

    display.setFont(font::obel_36pt, true, true);
    display.print("BIG", {{240, 240}, Anchor::Mode::BOTTOM_RIGHT}, Alignment::RIGHT, 1, palette::black);

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit TestScreen::update() {
    if (buttonManager.isClicked(config::ButtonName::CENTER))
        adjustRows = !adjustRows;

    int& target = adjustRows ? gridRows : gridCols;

    if (buttonManager.isClicked(config::ButtonName::LEFT))
        target = std::max(1, target - 1);
    else if (buttonManager.isClicked(config::ButtonName::RIGHT))
        ++target;

    draw();
    return Screen::Exit::NONE;
}
