#pragma once

#include "sdlpp/surface.hpp"
#include "vec.h"

struct Star {
    Veci pos;
    int index = 0;

    void draw(sdl::SurfaceView surface, struct Game &game);
};
