#include "shell.hpp"
#include <cstdint>

static bool isTerminator(char c) {
    return (c == '\r' || c == '\n');
}

static bool isCRLF(char last, char now) {
    return (last == '\r' && now == '\n');
}

void Shell::poll() {
    if (ready) {
        return; // if ready, wait for current command to be processed
    }

    while (stream.available() > 0) {
        int c = stream.read();

        // if discarding
        if (discarding) {
            if (isTerminator(c)) {
                discarding = false; // terminator ends discarding phase
            }
            continue; // else keep discarding input
        }
        
        // if current char is second half of CRLF, continue
        if (isCRLF(last, c)) {
            continue;
        }
        last = c;

        // if not discarding
        if (isTerminator(c)) { // and terminator encountered
            line[length] = '\0'; // insert the null terminator

            // parse the terminated line
            char* tok = strtok(line, " \t");

            while (tok != nullptr) {
                if (count == config::SHELL_MAX_ARGS) { // if max arguments exceeded
                    stream.println("too many arguments");
	                Serial.print(config::SHELL_PROMPT);
                    length = 0; // reset
                    count = 0; // reset
                    return; // return immediately - input fail
                }

                args[count++] = tok;
                tok = strtok(nullptr, " \t");
            }

            if (count == 0) {
                continue; // skip empty/whitespace only lines
            }
            
            // else success
            length = 0; // reset
            ready = true; // set ready
            return; // return immediately for processing
        }
        
        // else insert
        // SHELL_LINE_MAX - 1 so terminator can be inserted
        if (length < config::SHELL_LINE_MAX - 1) { // if length in valid range
            line[length++] = c; // insert and increment
        } else { // command too long
            Serial.println("command too long");
	        Serial.print(config::SHELL_PROMPT);
            length = 0; // reset
            discarding = true; // start discarding leftover input
            continue;
        }
    }
}

void Shell::reset() {
    count = 0;
    ready = false;
	Serial.print(config::SHELL_PROMPT);
}