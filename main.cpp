#include <iostream>
#include <unordered_map>
#include "Engine.h"

class Subject {
public:
    int f3(int arg1, int arg2) {
        std::cout << "f3 called with " << arg1 << ", " << arg2 << std::endl;
        return arg1 + arg2;
    }
};

int main() {
    Subject subj;

    Wrapper wrapper(&subj, &Subject::f3, {{"arg1", 0}, {"arg2", 0}});

    Engine engine;
    engine.register_command(&wrapper, "command1");

    std::cout << engine.execute("command1", {{"arg1", 4}, {"arg2", 5}}) << std::endl;

    return 0;
}