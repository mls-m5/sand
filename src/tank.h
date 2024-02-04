#pragma once

#include "resources.h"
#include "sandcanvas.h"
#include "sdlpp/surface.hpp"
#include <cmath>

struct Tank {
    int x = 0;
    int y = 0;
    int hp = 100;
    bool isActive = true;

    float angle = 1;

    struct Vec {
        float x;
        float y;
    };

    Vec getV() {
        return Vec{std::cos(angle), -std::sin(angle)};
    }

    void update(SandCanvas &canvas) {
        // For 10 pixels in each direction

        bool isOnGround = false;
        for (int i = -4; i < 4; ++i) {
            auto pixel = canvas.at(x, y + 3);
            if (pixel) {
                isOnGround = true;
            }
        }

        if (!isOnGround) {
            y += 1;
        }
    }

    void draw(sdl::SurfaceView surface, Resources &res) {
        res.tank.draw(surface, x, y);
        auto v = getV();
        res.crossHair.draw(surface, x + v.x * 20, y + v.y * 20);
    }
};
