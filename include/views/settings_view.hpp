#pragma once
#include "display/framebuffer.hpp"
#include "data/grid.hpp"
#include "other/config.hpp"
#include "other/state_value.hpp"

#include <cstdint>

class SettingsView {
public:
    enum class Field {
        BRIGHTNESS,
        ALWAYS_ON,
        SHUTDOWN,
    };

    struct Info {
        Field field {Field::BRIGHTNESS};
        bool adjusting {false};
        uint8_t brightness {config::TFT_BLK_DEFAULT_LEVEL};
        bool alwaysOn {false};
    };

    explicit SettingsView(Framebuffer& fb) :
        fb {fb},
        titleGrid {Grid::from(Box {Point {0, 26}, Dimensions {240, 16}}).setRows(1).setCols(1)},
        brightnessGrid {Grid::from(Box {Point {15, 55}, Dimensions {210, 44}}).setRows(2).setCols(1)},
        alwaysOnGrid {Grid::from(Box {Point {15, 110}, Dimensions {210, 30}}).setRows(2).setCols(1)},
        shutdownGrid {Grid::from(Box {Point {15, 150}, Dimensions {210, 36}}).setRows(2).setCols(1)},
        footerGrid {Grid::from(Box {Point {6, 204}, Dimensions {228, 28}}).setRows(2).setCols(3)} {}

    void init(const Info& info);
    void update(const Info& info);

private:
    Framebuffer& fb;
    Grid titleGrid;
    Grid brightnessGrid;
    Grid alwaysOnGrid;
    Grid shutdownGrid;
    Grid footerGrid;

    StateValue<int> fieldValue;
    StateValue<bool> adjustingValue;
    StateValue<int> brightnessValue;
    StateValue<bool> alwaysOnValue;
};
