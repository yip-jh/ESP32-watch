#include "views/test_view.hpp"

#include "display/palette.hpp"

void TestView::init() {
    hBarY.reset(0);
    vBarX.reset(180);
    circleX.reset(0);
    circleY.reset(90);
    fastBlink.reset(true);

    prevHBarTop       = -1;
    prevVBarLeft      = -1;
    prevCircleCenterX = -1;
    prevCircleCenterY = -1;

    framebuffer.fillScreen(palette::black);
    framebuffer.print("TEAR TEST", 1, palette::white, Position::TOP_LEFT, Point {6, 9});
}

void TestView::update() {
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
        framebuffer.fillRect(Box {Point {0, prevHBarTop}, Dimensions {kWidth, kBarH}}, palette::black);
    if (prevVBarLeft >= 0)
        framebuffer.fillRect(Box {Point {prevVBarLeft, kLabelHeight}, Dimensions {kBarW, kHeight - kLabelHeight}},
                             palette::black);
    if (prevCircleCenterX >= 0)
        framebuffer.fillCircle(Point {prevCircleCenterX, prevCircleCenterY}, kCircleR, palette::black);

    framebuffer.fillRect(Box {Point {0, hBarTop}, Dimensions {kWidth, kBarH}}, palette::cyan);
    framebuffer.fillRect(Box {Point {vBarLeft, kLabelHeight}, Dimensions {kBarW, kHeight - kLabelHeight}},
                         palette::red);
    framebuffer.fillCircle(Point {circleCenterX, circleCenterY}, kCircleR, palette::green);
    framebuffer.fillRect(Box {Point {170, 6}, Dimensions {64, 16}}, blinkOn ? palette::yellow : palette::black);

    prevHBarTop       = hBarTop;
    prevVBarLeft      = vBarLeft;
    prevCircleCenterX = circleCenterX;
    prevCircleCenterY = circleCenterY;
}
