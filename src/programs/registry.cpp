#include "programs/registry.hpp"
#include "programs/program.hpp"

#include <string_view>

// ======== PUBLIC METHODS ========

bool Registry::add(std::string_view name, Program& program) {
    if (programCount < config::MAX_PROGRAMS) {
        programEntries[programCount++] = Entry {name, &program};
        return true;
    }
    return false;
}

Program* Registry::find(std::string_view name) const {
    for (size_t i = 0; i < programCount; ++i) {
        const Entry& entry = programEntries[i];
        if (entry.name == name)
            return entry.program;
    }
    return nullptr;
}
