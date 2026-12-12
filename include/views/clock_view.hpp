#pragma once
#include "display/framebuffer.hpp"
#include "data/grid.hpp"
#include "data/time_fields.hpp"
#include "other/config.hpp"
#include "other/state_value.hpp"

class ClockView {
public:
    enum class Field {
        HOURS,
        MINUTES,
        SECONDS,
        MONTHDAY,
        MONTH,
        YEAR,
        USE_24HR,
    };

    struct Info {
        TimeFields time {};
        Field field {Field::HOURS};
        bool use24hr {config::DEFAULT_USE_24HR};
        bool adjusting {false};
        bool syncing {false};
    };

    explicit ClockView(Framebuffer& fb) :
        fb {fb},
        dateGrid {Grid::from(Box {Point {0, 26}, Dimensions {240, 16}}).setRows(1).setCols(1)},
        timeGrid {Grid::from(Box {Point {15, 82}, Dimensions {210, 56}}).setRows(1).setCols(1)},
        ampmGrid {Grid::from(Box {Point {35, 154}, Dimensions {36, 14}}).setRows(1).setCols(1)},
        secGrid {Grid::from(Box {Point {173, 154}, Dimensions {32, 14}}).setRows(1).setCols(1)},
        modeGrid {Grid::from(Box {Point {90, 172}, Dimensions {60, 14}}).setRows(1).setCols(1)},
        footerGrid {Grid::from(Box {Point {6, 204}, Dimensions {228, 28}}).setRows(2).setCols(3)} {}

    void init(const Info& info);
    void update(const Info& info);

private:
    Framebuffer& fb;
    Grid dateGrid;
    Grid timeGrid;
    Grid ampmGrid;
    Grid secGrid;
    Grid modeGrid;
    Grid footerGrid;

    StateValue<int> hour24Value;
    StateValue<int> minutesValue;
    StateValue<int> secondsValue;
    StateValue<int> monthDayValue;
    StateValue<int> monthValue;
    StateValue<int> yearValue;
    StateValue<int> fieldValue;
    StateValue<bool> adjustingValue;
    StateValue<bool> use24hrValue;
    StateValue<bool> isAmValue;
    StateValue<bool> syncingValue;
};
