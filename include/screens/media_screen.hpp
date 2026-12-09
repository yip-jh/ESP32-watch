#pragma once
#include "screens/screen.hpp"
#include "views/media_view.hpp"
#include "programs/media_controller.hpp"
#include "button/repeater.hpp"
#include "other/config.hpp"

/// BLE media control screen.
/// Controls:
/// - Unentered:
///     - Press left / press right: exit
///     - Click center: play/pause (while connected) or pair/cancel pair (while disconnected)
///     - Hold center: enter the first mode (connected only)
/// - In any mode:
///     - Click center: go to next mode
///     - Hold center: exit
///     - Hold left and right together: disconnect and return to the unentered state
/// - Modes (click left / click right):
///     - Track: previous / next track
///     - Volume: softer / louder
///     - Playback: rewind / fast forward
class MediaScreen : public Screen {
public:
    using Mode = MediaView::Mode;

private:
    MediaController& media;
    MediaView view;
    bool init {false};

    Mode state {Mode::UNENTERED};
    bool begun {false};        ///< Pairing requested via begin(), until connected or cancelled
    bool prevBothHeld {false}; ///< Left+right hold edge tracking for disconnect

    Repeater leftRepeater {config::ButtonName::LEFT, config::REPEAT_INTERVAL_MS};
    Repeater rightRepeater {config::ButtonName::RIGHT, config::REPEAT_INTERVAL_MS};

    void onFocus() override;
    void onUnfocus() override;

public:
    MediaScreen(ButtonManager& bm, Framebuffer& fb, MediaController& m) : Screen {bm}, media {m}, view {fb} {}

    Request update() override;
    void draw() override;
};
