#pragma once

#include "sdlpp/surface.hpp"

struct Projectile {
    float x = 0;
    float y = 0;
    float vx = 0;
    float vy = 0;

    bool isDead = false;

    void update(struct Game &game);

    void draw(sdl::SurfaceView surface, struct Resources &);
};
