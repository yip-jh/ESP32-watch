#include "shell/shell.hpp"
#include <cstring>

// ======== HELPERS ========

static constexpr bool isTerminator(char c) {
    return (c == '\r' || c == '\n');
}

static constexpr const char* whitespace = " \t";

// ======== PUBLIC METHODS ========

size_t Shell::getArgCount() const {
    return argCount;
}

const ArgArray& Shell::getArgs() const {
    return args;
}

Shell::Result Shell::poll() {
    argCount = 0;
    while (stream.available() > 0) {
        int c {stream.read()};
        if (discarding) {
            // A terminator ends the discarding phase
            if (isTerminator(c)) {
                discarding = false;
            }
            continue;
        }

        // Handle CRLF
        if (lastCharWasCR && c == '\n') {
            lastCharWasCR = false;
            continue;
        }
        lastCharWasCR = c == '\r';

        // Handle backspace / del
        if (c == '\b' || c == 127) {
            if (lineLength > 0) {
                --lineLength;
                stream.print("\b \b");
            }
            continue;
        }

        if (isTerminator(c)) {
            // Terminate the current line, then parse it
            lineBuffer[lineLength] = '\0';
            char* tok {strtok(lineBuffer.data(), whitespace)};
            while (tok != nullptr) {
                if (argCount == config::SHELL_MAX_ARGS) {
                    // Max arguments exceeded
                    lineLength = 0;
                    return Result::REJECTED;
                }
                args[argCount++] = tok;
                tok              = strtok(nullptr, whitespace);
            }

            // Reject lines that are empty or whitespace-only
            if (argCount == 0) {
                lineLength = 0;
                continue;
            } else {
                lineLength = 0;
                return Result::VALID;
            }
        }

        // Line is not yet terminated
        if (lineLength < config::SHELL_LINE_MAX - 1) {
            // Insert c if there is space in the buffer
            lineBuffer[lineLength++] = c;
        } else {
            // Reject and start discarding if maximum line length exceeded
            discarding = true;
            lineLength = 0;
            return Result::REJECTED;
        }
    }
    return Result::NONE;
}
