#pragma once

#include "resources.h"
#include "sandcanvas.h"
#include "sdlpp/surface.hpp"
#include "vec.h"
#include <cmath>

struct Tank {
    struct Settings {
        SandCanvas::SandPixel::Type groundType = SandCanvas::SandPixel::Sand;
    };

    Settings settings;

    int x = 0;
    int y = 0;
    int hp = 100;
    bool isActive = false;

    bool isDead = false;

    float angle = 1;
    float charge = 0;

    float size = 4;

    int direction = 1;

    Vecf getV() {
        return Vecf{std::cos(angle) * direction, -std::sin(angle)};
    }

    void update(struct Game &game);

    void draw(sdl::SurfaceView surface, Resources &res);

    void damage(Game &game, int amount);

    bool isCollision(float x, float y, float size);
};
