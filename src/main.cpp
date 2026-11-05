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

    shell.poll();
    Shell::State shellState = shell.getState();
    if (shellState != Shell::IDLE) {
        if (shellState == Shell::READY) {
            const size_t count = shell.getCount();
            const char* const* argv = shell.getArgs();
            Program* program = registry.find(argv[0]);
            if (program != nullptr) {
                program->handle(count, argv);
            } else {
                Serial.printf("[SHELL] Unknown command: %s\n", argv[0]);
            }
        } else if (shellState == Shell::REJECTED) {
            Serial.println("[SHELL] Command too long or too many arguments");
        }
        shell.finish();
        Serial.print(config::SHELL_PROMPT);
    }
}
