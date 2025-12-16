#pragma once

#include <functional>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

#include "WrapperBase.h"

template <typename T, typename... Args>
class Wrapper final : public WrapperBase {
    static constexpr size_t ARG_COUNT = sizeof...(Args);

    using Func = int (T::*)(Args...);

    Func func;
    std::function<T&()> get_obj;
    std::vector<std::string> arg_names;
    std::vector<int> default_values;

    //вызов с распаковкой параметров
    template <std::size_t... Indexes>
    int call_function(const std::array<int, ARG_COUNT>& args, std::index_sequence<Indexes...>) const {
        return (get_obj().*func)(args[Indexes]...);
    }

public:
        Wrapper(T* obj, const Func func, const ArgMap& argList) :
        func(func),
        get_obj([obj]() -> T& { return *obj; }) {

        if (argList.size() != ARG_COUNT) {
            throw std::invalid_argument("Wrong number of arguments");
        }

        for (const auto& [name, value] : argList) {
            arg_names.push_back(name);
            default_values.push_back(value);
        }
    }

    // конструктор с shared_ptr
    Wrapper(std::shared_ptr<T> obj, const Func func, const ArgMap& argList) :
        func(func),
        get_obj([obj = std::move(obj)]() -> T& { return *obj; }) {

        if (argList.size() != ARG_COUNT) {
            throw std::invalid_argument("Wrong number of arguments");
        }

        for (const auto& [name, value] : argList) {
            arg_names.push_back(name);
            default_values.push_back(value);
        }
    }

    //конструктор копирования
    Wrapper(const Wrapper& other) :
        func(other.func),
        get_obj(other.get_obj),
        arg_names(other.arg_names),
        default_values(other.default_values) {}

    //конструктор перемещения
    Wrapper(Wrapper&& other) noexcept :
        func(other.func),
        get_obj(std::move(other.get_obj)),
        arg_names(std::move(other.arg_names)),
        default_values(std::move(other.default_values)) {}

    //оператор копирования
    Wrapper& operator=(const Wrapper& other) {
        if (this != &other) {
            func = other.func;
            get_obj = other.get_obj;
            arg_names = other.arg_names;
            default_values = other.default_values;
        }
        return *this;
    }

    //оператор перемещения
    Wrapper& operator=(Wrapper&& other) noexcept {
        if (this != &other) {
            func = other.func;
            get_obj = std::move(other.get_obj);
            arg_names = std::move(other.arg_names);
            default_values = std::move(other.default_values);
        }
        return *this;
    }

    int execute(const ArgMap& args) override {
        std::array<int, ARG_COUNT> paramValues;

        for (size_t i = 0; i < ARG_COUNT; i++) {
            const std::string& argName = arg_names[i];
            auto it = args.find(argName);

            if (it != args.end()) {
                paramValues[i] = it->second;
            } else {
                paramValues[i] = default_values[i];
            }
        }

        //вызов с распакованными параметрами
        return call_function(paramValues, std::make_index_sequence<ARG_COUNT>{});
    }
};