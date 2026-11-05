#include <Arduino.h>
#include "shell.hpp"
#include "connection.hpp"
#include "registry.hpp"
#include <cstddef>

Shell shell{Serial};
WiFiConnection connection{Serial};
Registry registry{Serial};

void setup() {
    Serial.begin(config::SERIAL_BAUD);

    // initialize programs
    connection.init();

    // register programs
    if (!registry.add("wifi", connection)) {
        Serial.println("[SETUP] Registry full: \"wifi\" not registered");
    }

    Serial.print(config::SHELL_PROMPT);
}

void loop() {
    connection.update();

    Shell::Result res = shell.poll();

    switch (shell.poll()) {
        case Shell::Result::NONE:
            break;

        case Shell::Result::VALID: {
            const size_t argCount = shell.getArgCount();
            const char* const* argv = shell.getArgs();
            Program* program = registry.find(argv[0]);
            if (program != nullptr) {
                program->handle(argCount, argv);
            } else {
                Serial.printf("[SHELL] Unknown command: %s\n", argv[0]);
            }
            Serial.print(config::SHELL_PROMPT);
        } break;

        case Shell::Result::REJECTED: {
            Serial.println("[SHELL] Command too long or too many arguments");
            Serial.print(config::SHELL_PROMPT);
        } break;
    }
}
