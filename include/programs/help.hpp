#pragma once
#include "programs/program.hpp"

#include <array>
#include <string_view>

class Registry;

/// Accesses registered programs in Registry to print their usage or info.
/// Must only be instantiated by a Registry.
class Help : public Program {
private:
    Registry& self;

public:
    explicit Help(Registry& registry, Stream& s) : Program {s}, self {registry} {}
    constexpr const char* getUsage() const override {
        return "help [command]";
    }

    constexpr const char* getFullUsage() const override {
        return "help         | List all programs and their usage\n"
               "help command | Get detailed usage info of one program";
    }
    void handle(size_t argc, const ArgArray& argv) override;
};
