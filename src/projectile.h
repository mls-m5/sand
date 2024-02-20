#pragma once

#include "sandcanvas.h"
#include "sdlpp/surface.hpp"

struct Projectile {
    struct Settings {
        SandCanvas::SandPixel::Type hitType = SandCanvas::SandPixel::Sand;
    };

    float x = 0;
    float y = 0;
    float vx = 0;
    float vy = 0;
    struct Tank *source = nullptr;

    float size = 1;

    bool isDead = false;

    Settings settings;

    void update(struct Game &game);

    void draw(sdl::SurfaceView surface, struct Resources &);
};
