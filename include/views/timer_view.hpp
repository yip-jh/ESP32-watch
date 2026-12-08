#pragma once
#include "display/framebuffer.hpp"
#include "data/grid.hpp"
#include "data/duration.hpp"
#include "programs/timer.hpp"
#include "other/config.hpp"

class TimerView {
private:
    Framebuffer& fb;
    Grid titleGrid;
    Grid timeGrid;
    Grid doneGrid;
    Grid footerGrid;

    int prevHour {-1};
    int prevMinutes {-1};
    int prevSeconds {-1};
    int prevMs {-1};
    int prevRemainingMs {-1};
    int prevStartMs {-1};
    int prevField {-1};
    bool prevEntered {false};
    bool prevSetting {false};
    bool prevRunning {false};
    bool prevEnded {false};
    bool prevBlinkOn {false};

public:
    enum class Field {
        HOURS,
        MINUTES,
        SECONDS,
    };

    struct Info {
        Duration time {};
        Duration remaining {};
        Duration startDuration {};
        Field field {Field::HOURS};
        bool entered {false};
        bool setting {false};
        bool running {false};
        bool ended {false};
        bool overlay {false}; ///< indicates screen not focused, draw overlay
    };

    explicit TimerView(Framebuffer& fb) :
        fb {fb},
        titleGrid {Grid::from(Box {Point {0, 26}, Dimensions {240, 16}}).setRows(1).setCols(1)},
        timeGrid {Grid::from(Box {Point {15, 82}, Dimensions {210, 56}}).setRows(1).setCols(1)},
        doneGrid {Grid::from(Box {Point {168, 10}, Dimensions {68, 12}}).setRows(1).setCols(1)},
        footerGrid {Grid::from(Box {Point {6, 204}, Dimensions {228, 28}}).setRows(2).setCols(3)} {}

    void init(const Info& info);
    void update(const Info& info);
};
