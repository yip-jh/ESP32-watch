#include "screens/screen_manager.hpp"
#include "screens/screen.hpp"
#include "config.hpp"

/// ======== HELPERS ========

void ScreenManager::moveLeft() {
    currentScreenIndex = (currentScreenIndex == 0) ? screenCount - 1 : currentScreenIndex - 1;
}

void ScreenManager::moveRight() {
    currentScreenIndex = (currentScreenIndex + 1) % screenCount;
}

// ======== PUBLIC METHODS ========

void ScreenManager::update() {
    const Screen::Exit exit = screens[currentScreenIndex]->update();
    if (exit == Screen::Exit::LEFT) {
        moveLeft();
        screens[currentScreenIndex]->focus();

    } else if (exit == Screen::Exit::RIGHT) {
        moveRight();
        screens[currentScreenIndex]->focus();
    }
}

bool ScreenManager::add(Screen& screen) {
    if (screenCount >= config::MAX_SCREENS) return false;
    screens[screenCount++] = &screen;
    if (screenCount == 1) screen.focus(); // Focus the first screen
    return true;
}