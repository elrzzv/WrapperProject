#pragma once

#include "Wrapper.h"
#include <vector>
#include <string>
#include <stdexcept>
#include <any>
#include <utility>

class Engine {
    std::vector<std::pair<std::string, WrapperBase*>> commands;

public:
    Engine() = default;
    ~Engine() = default;

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    Engine(Engine&& other) noexcept : commands(std::move(other.commands)) {}
    Engine& operator=(Engine&& other) noexcept {
        if (this != &other) {
            commands = std::move(other.commands);
        }
        return *this;
    }

    template<typename T, typename Ret, typename... Args>
    void register_command(Wrapper<T, Ret, Args...>* wrapper, const std::string& name) {
        commands.emplace_back(name, wrapper);
    }

    std::any execute(const std::string& command_name, const ArgList& args = {}) {
        for (const auto& [name, wrapper] : commands) {
            if (name == command_name) {
                return wrapper->execute(args);
            }
        }
        throw std::invalid_argument("Command not found: " + command_name);
    }

    bool has_command(const std::string& command_name) const {
        for (const auto& [name, wrapper] : commands) {
            if (name == command_name) {
                return true;
            }
        }
        return false;
    }

    size_t command_count() const {
        return commands.size();
    }
};