#include "screens/media_screen.hpp"

// ======== PRIVATE METHODS ========

void MediaScreen::onFocus() {
    init         = true;
    state        = Mode::UNENTERED;
    prevBothHeld = false;
}

void MediaScreen::onUnfocus() {
    state        = Mode::UNENTERED;
    prevBothHeld = false;
}

// ======== PUBLIC METHODS ========

Screen::Request MediaScreen::update() {
    Screen::Request request {Screen::Request::NONE};
    if (!focused)
        return request;

    // Get button events used
    const bool leftPressed   = buttonManager.isPressed(config::ButtonName::LEFT);
    const bool leftClicked   = buttonManager.isClicked(config::ButtonName::LEFT);
    const bool centerClicked = buttonManager.isClicked(config::ButtonName::CENTER);
    const bool centerHeld    = buttonManager.isHeld(config::ButtonName::CENTER);
    const bool rightPressed  = buttonManager.isPressed(config::ButtonName::RIGHT);
    const bool rightClicked  = buttonManager.isClicked(config::ButtonName::RIGHT);

    leftRepeater.updateFrom(buttonManager);
    rightRepeater.updateFrom(buttonManager);

    // Pairing finished once connected
    if (begun && media.isConnected())
        begun = false;

    if (state == Mode::UNENTERED) {
        // Left/right press: exit screen
        if (leftPressed)
            request = Screen::Request::EXIT_LEFT;
        else if (rightPressed)
            request = Screen::Request::EXIT_RIGHT;

        // Center click: play/pause when connected, pair when disconnected,
        // cancel pairing when already pairing
        else if (centerClicked) {
            if (media.isConnected())
                media.press();
            else if (begun) {
                media.end();
                begun = false;
            } else {
                media.begin();
                begun = true;
            }
        }

        // Center hold: enter modes (connected only)
        else if (centerHeld && media.isConnected())
            state = Mode::TRACK;
        return request;
    }

    // Center hold: exit
    if (centerHeld) {
        state        = Mode::UNENTERED;
        prevBothHeld = false;
        return request;
    }

    // Left+right hold: disconnect and return to the unentered state (edge-triggered)
    const bool bothHeld =
        buttonManager.isHolding(config::ButtonName::LEFT) && buttonManager.isHolding(config::ButtonName::RIGHT);
    if (bothHeld && !prevBothHeld) {
        media.end();
        state = Mode::UNENTERED;
        return request;
    }
    prevBothHeld = bothHeld;

    // Center click: change mode
    if (centerClicked) {
        state = (state == Mode::TRACK) ? Mode::VOLUME : (state == Mode::VOLUME) ? Mode::PLAYBACK : Mode::TRACK;
    }

    if (leftClicked || leftRepeater.isRepeated()) {
        if (state == Mode::TRACK)
            media.prev();
        else if (state == Mode::PLAYBACK)
            media.rewind();
        else if (state == Mode::VOLUME)
            media.softer();
    } else if (rightClicked || rightRepeater.isRepeated()) {
        if (state == Mode::TRACK)
            media.next();
        else if (state == Mode::PLAYBACK)
            media.forward();
        else if (state == Mode::VOLUME)
            media.louder();
    }

    return request;
}

void MediaScreen::draw() {
    MediaView::Info info {};
    info.mode      = state;
    info.connected = media.isConnected();
    info.begun     = begun;

    if (init) {
        init = false;
        view.init(info);
    }
    view.update(info);
}
