#pragma once

#include "WrapperBase.h"
#include <functional>
#include <string>
#include <array>
#include <vector>
#include <stdexcept>
#include <memory>

template<typename T, typename Ret, typename... Args>
class Wrapper final : public WrapperBase {
    T* obj;
    Ret (T::*method)(Args...);
    ArgList defaults;
    std::vector<std::string> arg_names;

public:
    Wrapper(T* obj, Ret (T::*method)(Args...), const ArgList& defaults = {})
        : obj(obj), method(method), defaults(defaults) {

        if (defaults.size() != sizeof...(Args)) {
            throw std::invalid_argument("Number of default arguments must match number of method parameters");
        }

        arg_names.reserve(defaults.size());
        for (const auto& [name, value] : defaults) {
            arg_names.push_back(name);
        }
    }

    ~Wrapper() override = default;

    Wrapper(const Wrapper& other) = default;
    Wrapper(Wrapper&& other) noexcept = default;
    Wrapper& operator=(const Wrapper& other) = default;
    Wrapper& operator=(Wrapper&& other) noexcept = default;

    std::unique_ptr<WrapperBase> clone() const override {
        return std::make_unique<Wrapper>(*this);
    }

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
            const std::string& arg_name = arg_names[index];

            for (const auto& [name, value] : args) {
                if (name == arg_name) {
                    return value;
                }
            }

            return defaults[index].second;
        }

        throw std::invalid_argument("Argument index out of range");
    }

    template<std::size_t... I>
    std::any call_method(const std::array<int, sizeof...(Args)>& arr,
                        std::index_sequence<I...>) const {
        return (obj->*method)(arr[I]...);
    }
};