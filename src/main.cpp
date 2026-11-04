#include <Arduino.h>
#include "shell.hpp"
#include "connection.hpp"
#include "registry.hpp"

Shell shell{Serial};
WiFiConnection connection{Serial};
Registry registry{Serial};

void setup() {
    Serial.begin(config::SERIAL_BAUD);

    // initialize programs
    connection.init();

    // register programs
    registry.add("wifi", connection);

    Serial.print(config::SHELL_PROMPT);
}

void loop() {
    connection.update();

    shell.poll();
    if (shell.isReady()) {
        const int count = shell.getCount();
        const char* const* argv = shell.getArgs();
        if (count < 0) {
            Serial.println("[SHELL] Command too long or too many arguments");
        } else if (count > 0) {
            Program* program = registry.find(argv[0]);
            if (program != nullptr) {
                program->handle(count, argv);
            } else {
                Serial.printf("[SHELL] Unknown command: %s\n", argv[0]);
            }
        }
        shell.finish();
        Serial.print(config::SHELL_PROMPT);
    }
}
