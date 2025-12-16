#pragma once

#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "Wrapper.h"

class Engine {
    std::unordered_map<std::string, WrapperBase*> commands;

public:
    Engine() = default;
    ~Engine() = default;

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    Engine(Engine&&) = default;
    Engine& operator=(Engine&&) = default;

    template<typename T, typename... Args>
    void register_command(Wrapper<T, Args...>* wrapper, const std::string& name) {
        commands[name] = wrapper;
    }

    int execute(const std::string& command_name,
                const std::unordered_map<std::string, int>& args = {}) const {
        const auto it = commands.find(command_name);
        if (it == commands.end()) {
            throw std::invalid_argument("Command not found: " + command_name);
        }
        return it->second->execute(args);
    }
};