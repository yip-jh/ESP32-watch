#include <Arduino.h>
#include "shell.hpp"

Shell shell{Serial};

void setup() {
	Serial.begin(config::SERIAL_BAUD);

	Serial.print(config::SHELL_PROMPT);
}

void loop() {
	shell.poll();
	if (shell.ready) {
		Serial.printf("arg count: %i\n", shell.count);
		for (int i = 0; i < shell.count; ++i) {
			Serial.printf("arg %i: %s\n", i+1, shell.args[i]);
		}
		shell.reset();
	}
}
