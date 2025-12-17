#pragma once

#include "Wrapper.h"
#include <unordered_map>
#include <string>
#include <stdexcept>
#include <any>
#include <memory>

class Engine {
    std::unordered_map<std::string, std::unique_ptr<WrapperBase>> commands;

public:
    Engine() = default;
    ~Engine() = default;

    Engine(const Engine& other) {
        for (const auto& [name, wrapper] : other.commands) {
            if (wrapper) {
                commands[name] = wrapper->clone();
            }
        }
    }

    Engine& operator=(const Engine& other) {
        if (this != &other) {
            commands.clear();
            for (const auto& [name, wrapper] : other.commands) {
                if (wrapper) {
                    commands[name] = wrapper->clone();
                }
            }
        }
        return *this;
    }

    Engine(Engine&& other) noexcept = default;
    Engine& operator=(Engine&& other) noexcept = default;

    void register_command(std::unique_ptr<WrapperBase> wrapper, const std::string& name) {
        if (!wrapper) {
            throw std::invalid_argument("Cannot register null wrapper");
        }
        commands[name] = std::move(wrapper);
    }

    template<typename T, typename Ret, typename... Args>
    void register_command(T* obj, Ret (T::*method)(Args...),
                         const ArgList& defaults, const std::string& name) {
        auto wrapper = std::make_unique<Wrapper<T, Ret, Args...>>(obj, method, defaults);
        register_command(std::move(wrapper), name);
    }

    std::any execute(const std::string& command_name, const ArgList& args = {}) {
        auto it = commands.find(command_name);
        if (it != commands.end() && it->second) {
            return it->second->execute(args);
        }
        throw std::invalid_argument("Command not found: " + command_name);
    }

    bool has_command(const std::string& command_name) const {
        return commands.find(command_name) != commands.end();
    }

    size_t command_count() const {
        return commands.size();
    }

    void unregister_command(const std::string& command_name) {
        commands.erase(command_name);
    }

    void clear() {
        commands.clear();
    }
};