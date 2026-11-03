#include <Arduino.h>
#include "shell.hpp"
#include "registry.hpp"

Shell shell{Serial};
Registry registry{Serial};

void setup() {
    Serial.begin(config::SERIAL_BAUD);

    Serial.print(config::SHELL_PROMPT);
}

void loop() {
    shell.poll();
    if (shell.isReady()) {
        const int count = shell.getCount();
        const char* const* argv = shell.getArgs();
        if (count < 0) {
            Serial.println("too long or too many arguments");
        } else if (count > 0) {
            Program* program = registry.find(argv[0]);
            if (program != nullptr) {
                program->handle(count, argv);
            } else {
                Serial.printf("unknown command: %s\n", argv[0]);
            }
        }
        shell.finish();
        Serial.print(config::SHELL_PROMPT);
    }
}
