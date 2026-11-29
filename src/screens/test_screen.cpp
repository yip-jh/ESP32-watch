#include "screens/test_screen.hpp"

#include "config.hpp"
#include "display/grid.hpp"
#include "display/palette.hpp"

#include <algorithm>
#include <cstddef>

namespace {
    int gridRows {8};
    int gridCols {8};
    bool adjustRows {true};
}

// ======== PRIVATE METHODS ========

void TestScreen::draw() {
    display.fillScreen(palette::white);

    const BoundingBox bounds {{0, 0}, {config::TFT_WIDTH, config::TFT_HEIGHT}};
    const Grid grid {bounds, gridRows, gridCols};

    static constexpr uint16_t colors[] = {
        palette::red,
        palette::orange,
        palette::yellow,
        palette::green,
        palette::cyan,
        palette::blue,
        palette::magenta,
    };
    constexpr std::size_t colorCount = sizeof(colors) / sizeof(colors[0]);

    char label[8];
    for (int row {0}; row < gridRows; ++row) {
        for (int col {0}; col < gridCols; ++col) {
            const Point corner = grid.getPoint(row, col, Anchor::Mode::TOP_LEFT);
            display.print("+", {corner, Anchor::Mode::TOP_LEFT}, Alignment::LEFT, 1, palette::grey);

            std::snprintf(label, sizeof(label), "%d,%d", row, col);
            const Point center = grid.getPoint(row, col, Anchor::Mode::CENTER);
            display.print(
                label, {center, Anchor::Mode::CENTER}, Alignment::CENTER, 1, colors[(row + col) % colorCount]);
        }
    }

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
