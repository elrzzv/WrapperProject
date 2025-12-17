#pragma once

#include <vector>
#include <string>
#include <any>
#include <memory>
#include <utility>

using ArgPair = std::pair<std::string, int>;
using ArgList = std::vector<ArgPair>;

class WrapperBase {
public:
    virtual std::any execute(const ArgList& args) = 0;
    virtual ~WrapperBase() = default;
    virtual std::unique_ptr<WrapperBase> clone() const = 0;
};