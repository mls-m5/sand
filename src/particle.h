#pragma once

#include "sandcanvas.h"
#include "sdlpp/surface.hpp"
#include "vec.h"
#include <vector>

struct Particle {
    Vecf pos;
    Vecf vel;
    SandCanvas::SandPixel data;

    bool isDead = false;

    void update(struct Game &game);
};

void drawPixels(sdl::SurfaceView surface,
                const std::vector<Particle> &particles);
