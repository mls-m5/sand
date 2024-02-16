#pragma once

#include "resources.h"
#include "sdlpp/surface.hpp"
#include "vec.h"

struct Star {
    Veci pos;
    int index = 0;

    Color color = {255, 255, 255, 255};

    void draw(sdl::SurfaceView surface, struct Game &game);
};
