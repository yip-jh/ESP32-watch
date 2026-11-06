#pragma once
#include "Arduino.h"
#include "config.hpp"
#include <string_view>
#include <cstddef>
#include "program.hpp"

// Stores the names and pointers to each program for dispatching.
// Contains a built-in `Help` program.
class Registry {
private:
    struct Entry { // holds name and pointer to a program
        std::string_view name;
        Program* program_ptr;
    };
    Entry entries[config::MAX_PROGRAMS];
    size_t count = 0; // number of entries

    // help program (nested class), needs access to entries
    class Help : public Program {
    private:
        Registry& self; // inner class holds reference to outer instance

    public:
        explicit Help(Registry& registry, Stream& s) :
            Program{s},                        // call superclass constructor
            self{registry} {}                  // assign outer instance
        const char* getUsage() const override { // get one-line usage string
            return "help [command]";
        }
        const char* getInfo() const override { // get detailed usage info
            return "help         | list all programs and their usage\n"
                   "help command | get detailed usage info of one program\n";
        }
        void handle(size_t argc, const char* const* argv) override;
    };

    Help help; // outer class holds reference to inner instance

public:
    // constructor
    explicit Registry(Stream& s) :
        help(*this, s) {
        add("help", help); // register help
    }

    Registry(const Registry&) = delete;            // disallow copy construction
    Registry& operator=(const Registry&) = delete; // disallow copy assignment
                                                   // because help holds ptr to this

    // add a program. returns true if added else false (too many programs)
    bool add(std::string_view name, Program& program);

    // returns pointer to program with name, or nullptr if not found
    Program* find(std::string_view name) const;
};