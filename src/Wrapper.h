#pragma once

#include <functional>
#include <string>
#include <array>
#include <unordered_map>

#include "WrapperBase.h"

template<typename T, typename... Args>
class Wrapper final : public WrapperBase {
private:
    T* obj;
    int (T::*method)(Args...);
    std::unordered_map<std::string, int> defaults;

public:
    Wrapper(T* obj, int (T::*method)(Args...),
           const std::unordered_map<std::string, int>& defaults = {})
        : obj(obj), method(method), defaults(defaults) {}


    //конструктор копирования
    Wrapper(const Wrapper& other)
        : obj(other.obj), method(other.method), defaults(other.defaults) {}

    //конструктор перемещения
    Wrapper(Wrapper&& other) noexcept
        : obj(other.obj), method(other.method), defaults(std::move(other.defaults)) {
        other.obj = nullptr;
        other.method = nullptr;
    }

    //оператор копирования
    Wrapper& operator=(const Wrapper& other) {
        if (this != &other) {
            obj = other.obj;
            method = other.method;
            defaults = other.defaults;
        }
        return *this;
    }

    //оператор перемещения
    Wrapper& operator=(Wrapper&& other) noexcept {
        if (this != &other) {
            obj = other.obj;
            method = other.method;
            defaults = std::move(other.defaults);

            other.obj = nullptr;
            other.method = nullptr;
        }
        return *this;
    }

    int execute(const std::unordered_map<std::string, int>& args) override {
        std::array<int, sizeof...(Args)> arg_values;
        fill_args(arg_values, args, std::make_index_sequence<sizeof...(Args)>{});
        return call_method(arg_values, std::make_index_sequence<sizeof...(Args)>{});
    }

private:
    template<std::size_t... I>
    void fill_args(std::array<int, sizeof...(Args)>& arr,
                  const std::unordered_map<std::string, int>& args,
                  std::index_sequence<I...>) const {
        ((arr[I] = get_arg_value(args, I)), ...);
    }

    int get_arg_value(const std::unordered_map<std::string, int>& args,
                      const size_t index) const {
        const std::string arg_name = "arg" + std::to_string(index + 1);
        auto it = args.find(arg_name);
        if (it != args.end()) {
            return it->second;
        }

        auto def_it = defaults.find(arg_name);
        if (def_it != defaults.end()) {
            return def_it->second;
        }

        return 0;  // значение по умолчанию
    }

    template<std::size_t... I>
    int call_method(const std::array<int, sizeof...(Args)>& arr,
                   std::index_sequence<I...>) const {
        return (obj->*method)(arr[I]...);
    }
};