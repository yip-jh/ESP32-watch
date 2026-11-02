#include <Arduino.h>
#include "shell.hpp"

Shell shell{Serial};

void setup() {
    Serial.begin(config::SERIAL_BAUD);

    Serial.print(config::SHELL_PROMPT);
}

void loop() {
    shell.poll();
    if (shell.isReady()) {
        int count = shell.getCount();
        if (count < 0) {
            Serial.println("too long or too many arguments");
        } else if (count > 0) {
            // process command
            Serial.printf("arg count: %i\n", count);
            for (int i = 0; i < count; ++i) {
                Serial.printf("arg %i: %s\n", i + 1, shell.getArgs()[i]);
            }
        }
        shell.reset();
        Serial.print(config::SHELL_PROMPT);
    }
}
