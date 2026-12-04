#pragma once
#include "display/display.hpp"
#include "other/config.hpp"
#include "other/oscillator.hpp"
#include "other/pulser.hpp"

class TestView {
    Display& display;

    static constexpr int kWidth       = config::TFT_WIDTH;
    static constexpr int kHeight      = config::TFT_HEIGHT;
    static constexpr int kLabelHeight = 28;
    static constexpr int kBarH        = 18;
    static constexpr int kBarW        = 18;
    static constexpr int kCircleR     = 13;

    Oscillator<int> hBarY {kLabelHeight, kHeight - kBarH, 500, Oscillator<int>::Mode::SAWTOOTH};
    Oscillator<int> vBarX {0, kWidth - kBarW, 700, Oscillator<int>::Mode::SAWTOOTH};
    Oscillator<int> circleX {kCircleR, kWidth - kCircleR, 1250, Oscillator<int>::Mode::TRIANGLE};
    Oscillator<int> circleY {kLabelHeight + kCircleR, kHeight - kCircleR, 1700, Oscillator<int>::Mode::TRIANGLE};

    Pulser fastBlink {50};

    int prevHBarTop {-1};
    int prevVBarLeft {-1};
    int prevCircleCenterX {-1};
    int prevCircleCenterY {-1};

public:
    explicit TestView(Display& display) : display {display} {}

    void init();
    void draw();
};
