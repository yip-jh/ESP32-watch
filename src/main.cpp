#include <Arduino.h>
#include "shell.hpp"
#include "connection.hpp"
#include "registry.hpp"
#include "clock.hpp"
#include <cstddef>

unsigned long lastUpdate = 0;

Shell shell {Serial};
WiFiConnection wifi {Serial};
Clock myClock {Serial, wifi};
Registry registry {Serial};

void setup() {
    Serial.begin(config::SERIAL_BAUD);

    // Initialize programs
    wifi.init();
    myClock.init();

    // Register programs
    if (!registry.add("wifi", wifi)) Serial.println("[SETUP] Registry full: \"wifi\" not registered");
    if (!registry.add("clock", myClock)) Serial.println("[SETUP] Registry full: \"clock\" not registered");

    // Print the first shell prompt
    Serial.print(config::SHELL_PROMPT);
}

void loop() {
    // Update programs that require it
    unsigned long now = millis();
    if (now - lastUpdate >= config::UPDATE_INTERVAL_MS) {
        lastUpdate = now;
        wifi.update();
        myClock.update();
    }

    // Handle shell input
    switch (shell.poll()) {
        case Shell::Result::NONE: break;

        case Shell::Result::VALID: {
            const char* const* argv = shell.getArgs();
            const size_t argCount   = shell.getArgCount();
            Program* program        = registry.find(argv[0]);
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
