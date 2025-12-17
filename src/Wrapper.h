#pragma once

#include "WrapperBase.h"
#include <functional>
#include <string>
#include <array>
#include <vector>

template<typename T, typename Ret, typename... Args>
class Wrapper final : public WrapperBase {
    T* obj;
    Ret (T::*method)(Args...);
    ArgList defaults;
    std::vector<std::string> arg_names;

public:
    Wrapper(T* obj, Ret (T::*method)(Args...), const ArgList& defaults = {})
        : obj(obj), method(method), defaults(defaults) {

        for (const auto& [name, value] : defaults) {
            arg_names.push_back(name);
        }
    }

    Wrapper(const Wrapper& other) = default;
    Wrapper(Wrapper&& other) noexcept = default;
    Wrapper& operator=(const Wrapper& other) = default;
    Wrapper& operator=(Wrapper&& other) noexcept = default;
    ~Wrapper() = default;

    std::any execute(const ArgList& args) override {
        std::array<int, sizeof...(Args)> arg_values;
        fill_args(arg_values, args, std::make_index_sequence<sizeof...(Args)>{});
        return call_method(arg_values, std::make_index_sequence<sizeof...(Args)>{});
    }

private:
    template<std::size_t... I>
    void fill_args(std::array<int, sizeof...(Args)>& arr,
                  const ArgList& args,
                  std::index_sequence<I...>) const {
        ((arr[I] = get_arg_value(args, I)), ...);
    }

    int get_arg_value(const ArgList& args, size_t index) const {
        if (index < arg_names.size()) {
            const std::string arg_name = arg_names[index];

            // Ищем в переданных аргументах
            for (const auto& [name, value] : args) {
                if (name == arg_name) {
                    return value;
                }
            }

            // Ищем в значениях по умолчанию
            for (const auto& [name, value] : defaults) {
                if (name == arg_name) {
                    return value;
                }
            }
        }

        return 0;
    }

    template<std::size_t... I>
    std::any call_method(const std::array<int, sizeof...(Args)>& arr,
                        std::index_sequence<I...>) const {
        return (obj->*method)(arr[I]...);
    }
};