#include "screens/screen_manager.hpp"
#include "screens/screen.hpp"
#include "other/config.hpp"

/// ======== HELPERS ========

static size_t moveLeft(size_t current, size_t count) {
    return (current == 0) ? count - 1 : current - 1;
}

static size_t moveRight(size_t current, size_t count) {
    return (current + 1) % count;
}

// ======== PUBLIC METHODS ========

void ScreenManager::update() {
    if (screenCount == 0)
        return;

    const Screen::Exit exit = screens[currentScreenIndex]->update();

    size_t nextScreenIndex {currentScreenIndex};
    if (exit == Screen::Exit::LEFT) {
        nextScreenIndex = moveLeft(currentScreenIndex, screenCount);
    } else if (exit == Screen::Exit::RIGHT) {
        nextScreenIndex = moveRight(currentScreenIndex, screenCount);
    }

    if (nextScreenIndex != currentScreenIndex) {
        screens[currentScreenIndex]->unfocus();
        currentScreenIndex = nextScreenIndex;
        screens[currentScreenIndex]->focus();
    }
}

bool ScreenManager::add(Screen& screen) {
    if (screenCount >= config::MAX_SCREENS)
        return false;

    screens[screenCount++] = &screen;
    if (screenCount == 1)
        screen.focus(); // Focus the first screen

    return true;
}