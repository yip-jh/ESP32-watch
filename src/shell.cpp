#include "shell.hpp"

static constexpr bool isTerminator(char c) {
    return (c == '\r' || c == '\n');
}

static constexpr bool isCRLF(char last, char now) {
    return (last == '\r' && now == '\n');
}

static constexpr const char* whitespace = " \t";

void Shell::poll() {
    if (state != IDLE) {
        return; // wait for current command to be processed in main()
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
        if (isTerminator(c)) {   // and terminator encountered
            line[length] = '\0'; // insert the null terminator

            // parse the terminated line
            char* tok = strtok(line, whitespace);

            while (tok != nullptr) {
                if (count == config::SHELL_MAX_ARGS) { // if max arguments exceeded
                    state = REJECTED;
                    length = 0; // reset
                    return;     // return immediately - input fail
                }

                args[count++] = tok;
                tok = strtok(nullptr, whitespace);
            }

            if (count == 0) {
                length = 0; // reset in
                continue;   // skip empty/whitespace only lines
            }

            // else success
            length = 0; // reset
            state = READY;
            return; // return immediately for processing
        }

        // else insert
        // SHELL_LINE_MAX - 1 so terminator can be inserted
        if (length < config::SHELL_LINE_MAX - 1) { // if length in valid range
            line[length++] = c;                    // insert and increment
        } else {                                   // line too long
            state = REJECTED;
            length = 0;        // reset
            discarding = true; // start discarding leftover input
            return;
        }
    }
}

void Shell::finish() {
    count = 0;
    state = IDLE;
}

Shell::State Shell::getState() const {
    return state;
}

size_t Shell::getCount() const {
    return count;
}

const char* const* Shell::getArgs() const {
    return args;
}