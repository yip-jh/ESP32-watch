#include <Arduino.h>
#include "shell.hpp"
#include "connection.hpp"
#include "registry.hpp"
#include "clock.hpp"
#include <cstddef>
#include "button.hpp"

unsigned long lastUpdate {0};

ButtonManager buttonManager;
Shell shell {Serial};
WiFiConnection wifi {Serial};
Clock myClock {Serial, wifi};
Registry registry {Serial};

void setup() {
    Serial.begin(config::SERIAL_BAUD);

    // Initialize programs
    buttonManager.init();
    wifi.init();
    myClock.init();

    // Register programs
    if (!registry.add("wifi", wifi))
        Serial.println("[SETUP] Registry full: \"wifi\" not registered");
    if (!registry.add("clock", myClock))
        Serial.println("[SETUP] Registry full: \"clock\" not registered");

    // Print the first shell prompt
    Serial.print(config::SHELL_PROMPT);
}

void loop() {
    // Update programs that require it
    const unsigned long now {millis()};
    buttonManager.update();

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
            const char* const* argv {shell.getArgs()};
            const size_t argCount {shell.getArgCount()};
            Program* program {registry.find(argv[0])};
            if (program != nullptr) program->handle(argCount, argv);
            else Serial.printf("[SHELL] Unknown command: %s\n", argv[0]);
            Serial.print(config::SHELL_PROMPT);
        } break;

        case Shell::Result::REJECTED: {
            Serial.println("[SHELL] Command too long or too many arguments");
            Serial.print(config::SHELL_PROMPT);
        } break;
    }
}
