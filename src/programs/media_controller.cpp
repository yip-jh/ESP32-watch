#include "programs/media_controller.hpp"

#include "HijelHID_BLEKeyboard.h"

#include <string_view>

// ======== PUBLIC METHODS ========

void MediaController::begin() {
    keyboard.begin();
    active = true;
}

void MediaController::end() {
    keyboard.end();
    active    = false;
    connected = false;
}

void MediaController::update() {
    const bool current {keyboard.isPaired()};
    if (current != connected) {
        connected = current;
        stream.println(current ? "[MEDIA] Connected" : "[MEDIA] Disconnected");
    }
}

void MediaController::handle(size_t argc, const ArgArray& argv) {
    if (argc == 1) {
        stream.printf("[MEDIA] Status: %s\n", isConnected() ? "Connected" : "Not connected");
        return;
    }

    std::string_view flag {argv[1]};

    if (flag == "help") {
        stream.println(getFullUsage());
        return;
    }

    if (flag == "begin") {
        begin();
        return;
    }

    if (flag == "end") {
        end();
        return;
    }

    auto tryMediaFn = [this](auto fn) {
        if (!connected)
            stream.println("[MEDIA] Not connected");
        else
            (this->*fn)();
    };

    if (flag == "play")
        tryMediaFn(&MediaController::press);
    else if (flag == "prev")
        tryMediaFn(&MediaController::prev);
    else if (flag == "next")
        tryMediaFn(&MediaController::next);
    else if (flag == "forward")
        tryMediaFn(&MediaController::forward);
    else if (flag == "rewind")
        tryMediaFn(&MediaController::rewind);
    else if (flag == "louder")
        tryMediaFn(&MediaController::louder);
    else if (flag == "softer")
        tryMediaFn(&MediaController::softer);
    else
        stream.printf("unknown flag: %s\n", flag.data());
}

void MediaController::press() {
    if (connected)
        keyboard.tap(MEDIA_PLAY_PAUSE);
}

void MediaController::prev() {
    if (connected)
        keyboard.tap(MEDIA_PREV_TRACK);
}

void MediaController::next() {
    if (connected)
        keyboard.tap(MEDIA_NEXT_TRACK);
}

void MediaController::forward() {
    if (connected)
        keyboard.tap(MEDIA_FAST_FORWARD);
}

void MediaController::rewind() {
    if (connected)
        keyboard.tap(MEDIA_REWIND);
}

void MediaController::louder() {
    if (connected)
        keyboard.tap(MEDIA_VOLUME_UP);
}

void MediaController::softer() {
    if (connected)
        keyboard.tap(MEDIA_VOLUME_DOWN);
}

bool MediaController::isConnected() const {
    return connected;
}

bool MediaController::isActive() const {
    return active || connected;
}
