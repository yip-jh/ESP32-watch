#include "programs/help.hpp"
#include "programs/registry.hpp"

// ======== PUBLIC METHODS ========

void Help::handle(size_t argc, const ArgArray& argv) {
    // help: Print short usage of all commands
    if (argc == 1) {
        for (size_t i = 0; i < self.programCount; ++i) {
            stream.println(self.programEntries[i].program->getUsage());
        }
        return;
    }

    // help <command>: Print detailed info of one command
    Program* target = self.find(argv[1]);
    if (target != nullptr)
        stream.println(target->getFullUsage());
    else
        stream.printf("[HELP] command not found: %s\n", argv[1].data());
}
