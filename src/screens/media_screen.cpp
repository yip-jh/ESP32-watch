#include "screens/media_screen.hpp"

#include "display/palette.hpp"

// ======== PRIVATE METHODS ========

void MediaScreen::onFocus() {
    state = State::UNENTERED;
}

void MediaScreen::onUnfocus() {
    state = State::UNENTERED;
}

// ======== PRIVATE DISPLAY METHODS ========

void MediaScreen::draw() {
    display.fillScreen(palette::white);

    display.drawText(78, 10, "MEDIA", 2, palette::black);

    const bool connected {media.isConnected()};
    display.drawText(42, 40, connected ? "CONNECTED" : "DISCONNECTED", 2, connected ? palette::green : palette::black);

    const char* modeText = (state == State::UNENTERED)  ? "READY"
                           : (state == State::TRACK)    ? "TRACK"
                           : (state == State::PLAYBACK) ? "PLAYBACK"
                           : (state == State::VOLUME)   ? "VOLUME"
                                                        : "ADVERTISE";
    display.drawText(80, 115, modeText, 2, palette::black);

    switch (state) {
        case State::UNENTERED: display.drawText(108, 220, "play", 1, palette::black); break;

        case State::TRACK:
            display.drawText(5, 220, "prev track", 1, palette::black);
            display.drawText(93, 220, "next mode", 1, palette::black);
            display.drawText(175, 220, "next track", 1, palette::black);
            break;

        case State::PLAYBACK:
            display.drawText(5, 220, "rewind", 1, palette::black);
            display.drawText(93, 220, "next mode", 1, palette::black);
            display.drawText(193, 220, "forward", 1, palette::black);
            break;

        case State::VOLUME:
            display.drawText(5, 220, "volume down", 1, palette::black);
            display.drawText(93, 220, "next mode", 1, palette::black);
            display.drawText(181, 220, "volume up", 1, palette::black);
            break;

        case State::CONNECT:
            display.drawText(5, 220, "advertise", 1, palette::black);
            display.drawText(93, 220, "next mode", 1, palette::black);
            display.drawText(217, 220, "end", 1, palette::black);
            break;
    }

    display.render();
}

// ======== PUBLIC METHODS ========

Screen::Exit MediaScreen::update() {
    auto exit = Screen::Exit::NONE;
    if (!focused)
        return exit;

    if (state == State::UNENTERED) {
        // Left/right press: exit screen
        if (buttonManager.isPressed(Button::LEFT))
            exit = Screen::Exit::LEFT;
        else if (buttonManager.isPressed(Button::RIGHT))
            exit = Screen::Exit::RIGHT;

        // Center click: play/pause media
        else if (buttonManager.isClicked(Button::CENTER))
            media.press();

        // Center hold: enter modes
        else if (buttonManager.isHeld(Button::CENTER))
            state = State::TRACK;
    } else {
        // Center hold: exit
        if (buttonManager.isHeld(Button::CENTER))
            state = State::UNENTERED;

        // Center press: change mode
        if (buttonManager.isPressed(Button::CENTER)) {
            state = (state == State::TRACK)      ? State::PLAYBACK
                    : (state == State::PLAYBACK) ? State::VOLUME
                    : (state == State::VOLUME)   ? State::CONNECT
                                                 : State::TRACK;
        }

        if (buttonManager.isPressed(Button::LEFT)) {
            if (state == State::TRACK)
                media.prev();
            else if (state == State::PLAYBACK)
                media.rewind();
            else if (state == State::VOLUME)
                media.softer();
            else
                media.begin();
        } else if (buttonManager.isPressed(Button::RIGHT)) {
            if (state == State::TRACK)
                media.next();
            else if (state == State::PLAYBACK)
                media.forward();
            else if (state == State::VOLUME)
                media.louder();
            else
                media.end();
        }
    }

    draw();
    return exit;
}
