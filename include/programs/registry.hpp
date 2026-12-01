#pragma once
#include "other/config.hpp"
#include "programs/help.hpp"
#include "programs/program.hpp"

#include "Arduino.h"

#include <array>
#include <cstddef>
#include <string_view>

/// Stores the names and pointers to each program for dispatching.
/// Automatically registers an internal `Help` program.
/// Usage:
/// 1. In setup, add instantiated programs using `add()` with a string name.
/// 2. Get pointers to programs using `find(name)` (`nullptr` if not found).
class Registry {
private:
    struct Entry {
        std::string_view name;
        Program* program;
    };
    std::array<Entry, config::MAX_PROGRAMS> programEntries {};
    size_t programCount {0};

    friend class Help;
    Help help;

public:
    /// Creates internal Help program instance
    explicit Registry(Stream& s) : help(*this, s) {
        if (!add("help", help))
            s.println("[REGISTRY] \"help\" not registered");
    }

    Registry(const Registry&)            = delete; // Delete copy construction
    Registry& operator=(const Registry&) = delete; // Delete copy assignment

    /// Add a program to the registry.
    /// @param name The name to register under.
    /// @param program The program to register.
    /// @return `true` if the program was added, else `false` if unable because the
    /// program limit was reached.
    bool add(std::string_view name, Program& program);

    /// Find a program under the name it was registered with.
    /// @param name The name of the program to find.
    /// @return Pointer to the program if found, else `nullptr`.
    Program* find(std::string_view name) const;
};