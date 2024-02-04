#pragma once

#include <random>

inline auto randomGenerator = std::mt19937{std::random_device{}()};

inline int mrand(int min, int max) {
    return std::uniform_int_distribution<int>{min, max}(randomGenerator);
}
