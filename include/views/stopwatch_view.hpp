#pragma once
#include "display/framebuffer.hpp"
#include "data/grid.hpp"
#include "data/duration.hpp"
#include "programs/stopwatch.hpp"
#include "other/config.hpp"
#include "other/state_value.hpp"

class StopwatchView {
public:
    static constexpr size_t lapSlots {10}; ///< How many laps can fit on the screen

    struct Info {
        Duration time {};
        const Stopwatch::LapArray* laps {nullptr};
        size_t lapCount {1};
        size_t excluded {0}; ///< How many entries off the top to display
        bool entered {false};
        bool running {false};
        bool capped {false};
    };

    explicit StopwatchView(Framebuffer& fb) :
        fb {fb},
        titleGrid {Grid::from(Box {Point {0, 26}, Dimensions {240, 16}}).setRows(1).setCols(1)},
        timeGrid {Grid::from(Box {Point {15, 58}, Dimensions {210, 32}}).setRows(1).setCols(1)},
        lapsGrid {Grid::from(Box {Point {15, 118}, Dimensions {210, 70}}).setRows(5).setCols(2)},
        footerGrid {Grid::from(Box {Point {6, 204}, Dimensions {228, 28}}).setRows(2).setCols(3)} {}

    void init(const Info& info);
    void update(const Info& info);

private:
    Framebuffer& fb;
    Grid titleGrid;
    Grid timeGrid;
    Grid lapsGrid;
    Grid footerGrid;

    StateValue<int> hourValue;
    StateValue<int> minutesValue;
    StateValue<int> secondsValue;
    StateValue<int> msValue;
    StateValue<int> lapCountValue;
    StateValue<int> excludedValue;
    StateValue<bool> enteredValue;
    StateValue<bool> runningValue;
    StateValue<bool> cappedValue;
};
