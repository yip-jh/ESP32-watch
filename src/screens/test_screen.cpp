#include "screens/test_screen.hpp"

#include "display/display.hpp"
#include "display/palette.hpp"
#include "fonts/fonts.hpp"

// ======== PRIVATE METHODS ========

void TestScreen::onFocus() {
    hBarY.reset(0);
    vBarX.reset(180);
    circleX.reset(0);
    circleY.reset(90);
    fastBlink.reset(true);

    prevHBarTop       = -1;
    prevVBarLeft      = -1;
    prevCircleCenterX = -1;
    prevCircleCenterY = -1;

    display.fillScreen(palette::black);
    display.print("TEAR TEST", 1, palette::white, Position::TOP_LEFT, Point {6, 9});
    display.render();
}

void TestScreen::draw() {
    hBarY.update();
    vBarX.update();
    circleX.update();
    circleY.update();
    fastBlink.update();

    const int hBarTop       = hBarY.getValue();
    const int vBarLeft      = vBarX.getValue();
    const int circleCenterX = circleX.getValue();
    const int circleCenterY = circleY.getValue();
    const bool blinkOn      = fastBlink.isHigh();

    if (prevHBarTop >= 0)
        display.fillRect(Box {Point {0, prevHBarTop}, Dimensions {kWidth, kBarH}}, palette::black);
    if (prevVBarLeft >= 0)
        display.fillRect(Box {Point {prevVBarLeft, kLabelHeight}, Dimensions {kBarW, kHeight - kLabelHeight}},
                         palette::black);
    if (prevCircleCenterX >= 0)
        display.fillCircle(Point {prevCircleCenterX, prevCircleCenterY}, kCircleR, palette::black);

    display.fillRect(Box {Point {0, hBarTop}, Dimensions {kWidth, kBarH}}, palette::cyan);
    display.fillRect(Box {Point {vBarLeft, kLabelHeight}, Dimensions {kBarW, kHeight - kLabelHeight}}, palette::red);
    display.fillCircle(Point {circleCenterX, circleCenterY}, kCircleR, palette::green);
    display.fillRect(Box {Point {170, 6}, Dimensions {64, 16}}, blinkOn ? palette::yellow : palette::black);

    prevHBarTop       = hBarTop;
    prevVBarLeft      = vBarLeft;
    prevCircleCenterX = circleCenterX;
    prevCircleCenterY = circleCenterY;

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit TestScreen::update() {
    auto exit = Screen::Exit::NONE;

    if (buttonManager.isClicked(config::ButtonName::LEFT))
        exit = Screen::Exit::LEFT;
    else if (buttonManager.isClicked(config::ButtonName::RIGHT))
        exit = Screen::Exit::RIGHT;

    draw();
    return exit;
}
