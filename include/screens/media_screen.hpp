#pragma once

#include "screen.hpp"
#include "button.hpp"
#include "display/display.hpp"
#include "programs/media_controller.hpp"

/// BLE media control screen.
/// Controls:
/// - Unentered:
///     - Press left/right: exit.
///     - Click center: play/pause
///     - Hold center: enter the first Mode.
/// - In any mode:
///     - Press center to go to next mode
///     - Hold center to exit
/// - Modes:
///     - Track: Left press for prev track, right press for next track
///     - Playback: Left press to rewind, right press to fast forward
///     - Volume: Left press for softer, right press for louder
///     - Connect: Left press to advertise, right press to end
class MediaScreen : public Screen {
private:
    enum class State { UNENTERED, TRACK, PLAYBACK, VOLUME, CONNECT };
    State state {State::UNENTERED};

    MediaController& media;

    void onFocus() override;
    void onUnfocus() override;

    void draw();

public:
    MediaScreen(Stream& s, ButtonManager& bm, Display& d, MediaController& m) : Screen {s, bm, d}, media {m} {}

    Screen::Exit update() override;
};
