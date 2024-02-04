#pragma once

#include "resources.h"
#include "sandcanvas.h"
#include "sdlpp/surface.hpp"
#include <cmath>

struct Tank {
    int x = 0;
    int y = 0;
    int hp = 100;
    bool isActive = false;

    float angle = 1;

    struct Vec {
        float x;
        float y;
    };

    Vec getV() {
        return Vec{std::cos(angle), -std::sin(angle)};
    }

    void update(struct Game &game);

    void draw(sdl::SurfaceView surface, Resources &res);
};
