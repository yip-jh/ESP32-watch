#include "button/button.hpp"
#include "programs/clock.hpp"
#include "programs/connection.hpp"
#include "programs/media_controller.hpp"
#include "programs/stopwatch.hpp"
#include "programs/timer.hpp"
#include "programs/registry.hpp"
#include "shell/shell.hpp"
#include "display/display.hpp"
#include "screens/screen_manager.hpp"
#include "screens/clock_screen.hpp"
#include "screens/stopwatch_screen.hpp"
#include "screens/timer_screen.hpp"
#include "screens/media_screen.hpp"
#include "screens/settings_screen.hpp"
#include "other/config.hpp"
#include "other/sleep.hpp"

#include <Arduino.h>

#include <cstddef>

unsigned long lastUpdate {0};

// Managers
ButtonManager buttonManager;
ScreenManager screenManager;

// Shell
Shell shell {Serial};

// Programs
Registry registry {Serial};
WiFiConnection wifi {Serial};
Clock myClock {Serial, wifi};
Stopwatch stopwatch {Serial};
Timer timer {Serial};
MediaController mediaController {Serial};

// Display and screens
Display display;
ClockScreen clockScreen {buttonManager, display.getFramebuffer(), myClock};
StopwatchScreen stopwatchScreen {buttonManager, display.getFramebuffer(), stopwatch};
TimerScreen timerScreen {buttonManager, display.getFramebuffer(), timer};
MediaScreen mediaScreen {buttonManager, display.getFramebuffer(), mediaController};
SettingsScreen settingsScreen {buttonManager, display};

// ======== SETUP ========

void setup() {
    Serial.begin(config::SERIAL_BAUD);
    Serial.setTxTimeoutMs(0); // Stops blocking when not monitoring

    // Initialize
    display.init(); // Initialize first for big framebuffer
    buttonManager.init();
    wifi.init();
    myClock.init();

    // Register programs
    auto registerProgram = [&](const char* name, Program& program) {
        if (!registry.add(name, program))
            Serial.printf("[SETUP] \"%s\" not registered\n", name);
    };

    registerProgram("wifi", wifi);
    registerProgram("clock", myClock);
    registerProgram("stopwatch", stopwatch);
    registerProgram("timer", timer);
    registerProgram("media", mediaController);

    // Add screens
    auto registerScreen = [&](const char* name, Screen& screen) {
        if (!screenManager.add(screen))
            Serial.printf("[SETUP] \"%s\" not registered\n", name);
    };

    registerScreen("clockScreen", clockScreen);
    registerScreen("stopwatchScreen", stopwatchScreen);
    registerScreen("timerScreen", timerScreen);
    registerScreen("mediaScreen", mediaScreen);
    registerScreen("settingsScreen", settingsScreen);

    // Print the first shell prompt
    Serial.print(config::SHELL_PROMPT);
}

// ======== LOOP ========

void loop() {
    // Update every loop
    stopwatch.update();
    timer.update();
    mediaController.update();
    buttonManager.update();
    screenManager.update();
    display.render();

    // Update on interval gate
    const unsigned long now {millis()};
    if (now - lastUpdate >= config::UPDATE_INTERVAL_MS) {
        lastUpdate = now;
        wifi.update();
        myClock.update();
    }

    // Handle shell input
    switch (shell.poll()) {
        case Shell::Result::NONE: break;

        case Shell::Result::VALID: {
            auto argv {shell.getArgs()};
            const size_t argCount {shell.getArgCount()};
            Program* program {registry.find(argv[0])};
            if (program != nullptr)
                program->handle(argCount, argv);
            else
                Serial.printf("[SHELL] Unknown command: %s\n", argv[0].data());
            Serial.print(config::SHELL_PROMPT);
        } break;

        case Shell::Result::REJECTED: {
            Serial.println("[SHELL] Command too long or too many arguments");
            Serial.print(config::SHELL_PROMPT);
        } break;
    }

    // Light sleep if idle unless always-on is enabled, media is active, or WiFi is not idle
    const bool idle = millis() - buttonManager.getLastActivity() >= config::IDLE_SLEEP_MS;
    if (idle && !settingsScreen.isAlwaysOn() && !mediaController.isActive() &&
        wifi.getState() == WiFiConnection::State::NOT_CONNECTED)
        Sleep::light(display, buttonManager);
}
