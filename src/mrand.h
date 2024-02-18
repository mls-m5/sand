#pragma once

#include <random>

inline auto randomGenerator = std::mt19937{std::random_device{}()};

template <typename T = int>
inline T mrand(T min, T max) {
    return std::uniform_int_distribution<T>{min, max}(randomGenerator);
}

inline float mrandf(float min, float max) {
    return std::uniform_real_distribution<float>{min, max}(randomGenerator);
}

inline float nrandf(float mean, float stddev) {
    return std::normal_distribution<float>{mean, stddev}(randomGenerator);
}
