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
    for (size_t i = 0; i < count; ++i) {
        const Entry& entry = entries[i];
        if (entry.name == name) {
            return entry.program_ptr;
        }
    }
    return nullptr;
}

void Registry::Help::handle(size_t argc, const char* const* argv) {
    if (argc == 1) {
        // list all commands (short usage string)
        stream.println("[HELP] available commands:");
        for (size_t i = 0; i < self.count; ++i) {
            stream.print("  ");
            stream.println(self.entries[i].program_ptr->getUsage());
        }
    } else {
        // return detailed usage of one command
        Program* target = self.find(argv[1]);
        if (target != nullptr) {
            stream.print(target->getInfo());
        } else {
            stream.printf("[HELP] command not found: %s\n", argv[1]);
        }
    }
}
