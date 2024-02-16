#pragma once

template <typename T>
struct Vec2 {
    T x = 0;
    T y = 0;

    Vec2 operator+(const Vec2 &other) const {
        return Vec2{x + other.x, y + other.y};
    }

    Vec2 operator-(const Vec2 &other) const {
        return Vec2{x - other.x, y - other.y};
    }

    Vec2 operator*(T scalar) const {
        return Vec2{x * scalar, y * scalar};
    }

    T operator*(const Vec2 &other) const {
        return x * other.x + y * other.y;
    }

    Vec2 operator/(T scalar) const {
        return Vec2{x / scalar, y / scalar};
    }

    Vec2 &operator+=(const Vec2 &other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Vec2 &operator-=(const Vec2 &other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    Vec2 &operator*=(T scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }
};

using Vecf = Vec2<float>;
using Veci = Vec2<int>;
