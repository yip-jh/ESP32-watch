#include "screens/test_screen.hpp"

#include "display/palette.hpp"

// ======== PRIVATE METHODS ========

void TestScreen::draw() {
    display.fillScreen(palette::white);

    const TextChunk textChunks[] = {
        {"red, \n", palette::red},
        {"orange, \n", palette::orange},
        {"yellow, ", palette::yellow},
        {"green, \n", palette::green},
        {"blue", palette::blue},
    };

    display.print(textChunks, 5, {{0, 0}, Anchor::Mode::TOP_LEFT}, Alignment::CENTER);

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit TestScreen::update() {
    draw();
    return Screen::Exit::NONE;
}
