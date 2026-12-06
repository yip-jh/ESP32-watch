#pragma once
#include "display/framebuffer.hpp"
#include "data/grid.hpp"
#include "data/duration.hpp"
#include "programs/stopwatch.hpp"
#include "other/config.hpp"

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

    int prevHour {-1};
    int prevMinutes {-1};
    int prevSeconds {-1};
    int prevMs {-1};
    int prevLapCount {-1};
    int prevExcluded {-1};
    bool prevEntered {false};
    bool prevRunning {false};
    bool prevCapped {false};
};
