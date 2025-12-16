#pragma once
#include <unordered_map>
#include <string>

using ArgMap = std::unordered_map<std::string, int>;

class WrapperBase {
    public:
    virtual int execute(const ArgMap& args) = 0;
    virtual ~WrapperBase() = default;
};