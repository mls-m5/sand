#pragma once

struct Vecf {
    float x = 0;
    float y = 0;

    Vecf operator+(const Vecf &other) const {
        return Vecf{x + other.x, y + other.y};
    }

    Vecf operator-(const Vecf &other) const {
        return Vecf{x - other.x, y - other.y};
    }

    Vecf operator*(float scalar) const {
        return Vecf{x * scalar, y * scalar};
    }

    float operator*(const Vecf &other) const {
        return x * other.x + y * other.y;
    }

    Vecf operator/(float scalar) const {
        return Vecf{x / scalar, y / scalar};
    }

    Vecf &operator+=(const Vecf &other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Vecf &operator-=(const Vecf &other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    Vecf &operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }
};
