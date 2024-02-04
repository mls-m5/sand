#pragma once

#include "resources.h"
#include "sandcanvas.h"
#include "sdlpp/surface.hpp"
#include "tank.h"
#include <vector>

struct Game {
    SandCanvas _canvas;

    std::vector<Tank> _tanks;

    Resources _res;

    Game(int width, int height)
        : _canvas{width, height} {
        _canvas.randomInit();
        _canvas.createBox(SandCanvas::SandPixel{{255, 0, 0, 255},
                                                SandCanvas::SandPixel::Water},
                          100,
                          100,
                          10,
                          100);

        _tanks.resize(2);

        for (auto &tank : _tanks) {
            tank.x = rand() % width;
            tank.y = 0;
        }
    }

    void update();

    void draw(sdl::SurfaceView surface);
};
