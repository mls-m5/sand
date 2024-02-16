#pragma once

#include "resources.h"
#include "sdlpp/surface.hpp"
#include "vec.h"

#include <vector>

struct Smoke {
    Vecf pos;
    Vecf vel;

    Color color;

    int time = 0;
    float heat = 1;

    bool isDead = false;

    void update(struct Game &game);
};

void draw(sdl::SurfaceView surface, const std::vector<Smoke> &particles);
