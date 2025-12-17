#include <iomanip>
#include <iostream>
#include <vector>
#include <utility>
#include "Engine.h"

void print_any(const std::any& value) {
    if (value.type() == typeid(int)) {
        std::cout << std::any_cast<int>(value);
    } else if (value.type() == typeid(double)) {
        std::cout << std::fixed << std::setprecision(2) << std::any_cast<double>(value);
    } else if (value.type() == typeid(float)) {
        std::cout << std::fixed << std::setprecision(2) << std::any_cast<float>(value);
    } else if (value.type() == typeid(long long)) {
        std::cout << std::any_cast<long long>(value);
    } else if (value.type() == typeid(bool)) {
        std::cout << (std::any_cast<bool>(value) ? "true" : "false");
    } else if (value.type() == typeid(std::string)) {
        std::cout << std::any_cast<std::string>(value);
    } else {
        std::cout << "[unknown type: " << value.type().name() << "]";
    }
}

class Subject {
public:
    int f3(int arg1, int arg2) {
        std::cout << "f3 called with " << arg1 << ", " << arg2 << std::endl;
        return arg1 + arg2;
    }
};

int main() {
    Subject subj;

    Engine engine;
    engine.register_command(new Wrapper(&subj, &Subject::f3, {{"arg1", 0}, {"arg2", 0}}), "command1");

    std::any res = engine.execute("command1", {{"arg1", 4}, {"arg2", 5}});
    print_any(res);

    return 0;
}