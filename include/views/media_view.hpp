#pragma once
#include "display/framebuffer.hpp"
#include "data/grid.hpp"
#include "other/config.hpp"
#include "other/oscillator.hpp"
#include "other/state_value.hpp"

#include <array>

class MediaView {
public:
    static constexpr size_t barCount {16}; ///< Spectrum bars
    enum class Mode {
        UNENTERED,
        TRACK,
        VOLUME,
        PLAYBACK,
    };

    struct Info {
        Mode mode {Mode::UNENTERED};
        bool connected {false};
        bool begun {false};
    };

    // Layout follows ClockView: top line, centered big connection status,
    // then the same 2-row bottom bar.
    explicit MediaView(Framebuffer& fb) :
        fb {fb},
        titleGrid {Grid::from(Box {Point {0, 26}, Dimensions {240, 16}}).setRows(1).setCols(1)},
        pairingGrid {Grid::from(Box {Point {15, 52}, Dimensions {210, 16}}).setRows(1).setCols(1)},
        connGrid {Grid::from(Box {Point {15, 82}, Dimensions {210, 56}}).setRows(1).setCols(1)},
        specGrid {Grid::from(Box {Point {15, 148}, Dimensions {210, 44}}).setRows(1).setCols(1)},
        footerGrid {Grid::from(Box {Point {6, 204}, Dimensions {228, 28}}).setRows(2).setCols(3)},
        oscillators {
            Oscillator<float>(0.0f, 1.0f, 900UL, Oscillator<float>::Mode::SINE, 0),
            Oscillator<float>(0.0f, 1.0f, 963UL, Oscillator<float>::Mode::SINE, 23),
            Oscillator<float>(0.0f, 1.0f, 1026UL, Oscillator<float>::Mode::SINE, 46),
            Oscillator<float>(0.0f, 1.0f, 1089UL, Oscillator<float>::Mode::SINE, 69),
            Oscillator<float>(0.0f, 1.0f, 1152UL, Oscillator<float>::Mode::SINE, 92),
            Oscillator<float>(0.0f, 1.0f, 1215UL, Oscillator<float>::Mode::SINE, 115),
            Oscillator<float>(0.0f, 1.0f, 1278UL, Oscillator<float>::Mode::SINE, 138),
            Oscillator<float>(0.0f, 1.0f, 1341UL, Oscillator<float>::Mode::SINE, 161),
            Oscillator<float>(0.0f, 1.0f, 1404UL, Oscillator<float>::Mode::SINE, 184),
            Oscillator<float>(0.0f, 1.0f, 1467UL, Oscillator<float>::Mode::SINE, 207),
            Oscillator<float>(0.0f, 1.0f, 1530UL, Oscillator<float>::Mode::SINE, 230),
            Oscillator<float>(0.0f, 1.0f, 1593UL, Oscillator<float>::Mode::SINE, 253),
            Oscillator<float>(0.0f, 1.0f, 1656UL, Oscillator<float>::Mode::SINE, 276),
            Oscillator<float>(0.0f, 1.0f, 1719UL, Oscillator<float>::Mode::SINE, 299),
            Oscillator<float>(0.0f, 1.0f, 1782UL, Oscillator<float>::Mode::SINE, 322),
            Oscillator<float>(0.0f, 1.0f, 1845UL, Oscillator<float>::Mode::SINE, 345),
        } {}

    void init(const Info& info);
    void update(const Info& info);

private:
    Framebuffer& fb;
    Grid titleGrid;
    Grid pairingGrid;
    Grid connGrid;
    Grid specGrid;
    Grid footerGrid;

    std::array<Oscillator<float>, barCount> oscillators; ///< One sine oscillator per spectrum bar

    StateValue<int> modeValue;
    StateValue<bool> connectedValue;
    StateValue<bool> begunValue;
};
