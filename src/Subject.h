#pragma once

#include <string>
#include <vector>
#include <cmath>

class Subject {
public:
    int sum(int a, int b) {
        return a + b;
    }

    int multiply(int a, int b, int c) {
        return a * b * c;
    }

    double power(int base, int exponent) {
        return std::pow(base, exponent);
    }

    bool is_divisible(int number, int divisor) {
        return divisor != 0 && number % divisor == 0;
    }

    std::string generate_string(int count, char symbol) {
        return std::string(count, symbol);
    }

    float average(int a, int b) {
        return (a + b) / 2.0f;
    }

    int maximum(int a, int b, int c) {
        return std::max(a, std::max(b, c));
    }

    std::string concatenate(int a, int b, int c) {
        return std::to_string(a) + std::to_string(b) + std::to_string(c);
    }
};