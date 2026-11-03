#include "registry.hpp"
#include <string_view>
#include <Arduino.h>
#include "program.hpp"

bool Registry::add(std::string_view name, Program& program) {
    if (count < config::MAX_PROGRAMS) {
        entries[count++] = Entry{name, &program};
        return true;
    }
    return false;
}

Program* Registry::find(std::string_view name) const {
    for (const auto& entry : entries) {
        if (entry.name == name) {
            return entry.program_ptr;
        }
    }
    return nullptr;
}

void Registry::Help::handle(size_t argc, const char* const* argv) {
    if (argc == 1) {
        // list all commands
        Serial.println("[HELP] available commands:");
        for (size_t i = 0; i < self.count; ++i) {
            stream.print("  ");
            stream.println(self.entries[i].program_ptr->getUsage());
        }
    } else if (argc >= 2) {
        // return usage of one command
        Program* target = self.find(argv[1]);
        if (target != nullptr) {
            stream.println(target->getUsage());
        } else {
            stream.printf("[HELP] command not found: %s\n", argv[1]);
        }
    }
}

const char* Registry::Help::getUsage() const {
    return "help [command]";
}
