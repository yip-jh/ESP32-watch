#include "screens/screen_manager.hpp"
#include "screens/screen.hpp"
#include "other/config.hpp"

// ======== PUBLIC METHODS ========

void ScreenManager::update() {
    if (screenCount == 0)
        return;

    // Update all screens
    for (size_t i {0}; i < screenCount; ++i)
        requests[i] = screens[i]->update();

    // Find next screen index
    bool found {false};
    size_t nextScreenIndex {currentScreenIndex};

    // Current screen: check EXIT_LEFT and EXIT_RIGHT
    const Screen::Request currentScreenRequest = requests[currentScreenIndex];
    if (currentScreenRequest == Screen::Request::EXIT_LEFT)
        nextScreenIndex = (currentScreenIndex == 0) ? screenCount - 1 : currentScreenIndex - 1;
    else if (currentScreenRequest == Screen::Request::EXIT_RIGHT)
        nextScreenIndex = (currentScreenIndex + 1) % screenCount;
    else if (currentScreenRequest == Screen::Request::FORCE_CURRENT)
        found = true;

    // Other screens: check FORCE_CURRENT
    if (!found) {
        for (size_t i {0}; i < screenCount; ++i) {
            if (i == currentScreenIndex)
                continue;
            if (requests[i] == Screen::Request::FORCE_CURRENT) {
                nextScreenIndex = i;
                found           = true;
                break;
            }
        }
    }

    if (nextScreenIndex != currentScreenIndex) {
        screens[currentScreenIndex]->unfocus();
        currentScreenIndex = nextScreenIndex;
        screens[currentScreenIndex]->focus();
    }

    screens[currentScreenIndex]->draw();

    // Draw overlays
    for (size_t i {0}; i < screenCount; ++i)
        if (i != currentScreenIndex && requests[i] == Screen::Request::OVERLAY)
            screens[i]->draw();
}

bool ScreenManager::add(Screen& screen) {
    if (screenCount >= config::MAX_SCREENS)
        return false;

    screens[screenCount++] = &screen;
    if (screenCount == 1)
        screen.focus(); // Focus the first screen

    return true;
}