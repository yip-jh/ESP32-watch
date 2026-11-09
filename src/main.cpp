#include "button.hpp"
#include "programs/clock.hpp"
#include "programs/connection.hpp"
#include "registry.hpp"
#include "shell.hpp"
#include "display/display.hpp"

#include <Arduino.h>

#include <cstddef>

unsigned long lastUpdate {0};

// Screen / Display
Display display;

// Managers
ButtonManager buttonManager;

// Shell
Shell shell {Serial};

// Programs
Registry registry {Serial};
WiFiConnection wifi {Serial};
Clock myClock {Serial, wifi};

// ======== SETUP ========

void setup() {
    Serial.begin(config::SERIAL_BAUD);

    // Initialize
    buttonManager.init();
    wifi.init();
    myClock.init();
    display.init();

    // Register programs
    if (!registry.add("wifi", wifi)) Serial.println("[SETUP] \"wifi\" not registered");
    if (!registry.add("clock", myClock)) Serial.println("[SETUP] \"clock\" not registered");

    // Print the first shell prompt
    Serial.print(config::SHELL_PROMPT);

    // Print debug display
    display.fill(ST77XX_BLUE);
    display.drawText(80, 80, "hello world", 2, ST77XX_WHITE);
}

// ======== LOOP ========

void loop() {
    // Update managers
    buttonManager.update();

    // Update programs (interval gated)
    const unsigned long now {millis()};
    if (now - lastUpdate >= config::UPDATE_INTERVAL_MS) {
        lastUpdate = now;
        wifi.update();
        myClock.update();
    }

    // Print button debug output
    for (size_t i = 0; i < config::BUTTON_COUNT; ++i) {
        Button::Event event = buttonManager.getEvent(static_cast<config::ButtonName>(i));
        if (event != Button::Event::NONE)
            Serial.printf("Button %i event: %d\n", i, static_cast<int>(event));
    }

    // Handle shell input
    switch (shell.poll()) {
        case Shell::Result::NONE: break;

        case Shell::Result::VALID: {
            auto argv {shell.getArgs()};
            const size_t argCount {shell.getArgCount()};
            Program* program {registry.find(argv[0])};
            if (program != nullptr) program->handle(argCount, argv);
            else Serial.printf("[SHELL] Unknown command: %s\n", argv[0].data());
            Serial.print(config::SHELL_PROMPT);
        } break;

        case Shell::Result::REJECTED: {
            Serial.println("[SHELL] Command too long or too many arguments");
            Serial.print(config::SHELL_PROMPT);
        } break;
    }
}
