#pragma once

#include "sdlpp/pixels.hpp"
#include "sdlpp/surface.hpp"
#include <bit>
#include <cmath>

inline void drawRect(sdl::SurfaceView surface,
                     int x,
                     int y,
                     int width,
                     int height,
                     sdl::Color color) {
    auto rect = sdl::Rect{x, y, width, height};
    surface.fillRect(rect, color);
}

inline void drawLine(sdl::SurfaceView surface,
                     int x1,
                     int y1,
                     int x2,
                     int y2,
                     sdl::Color color) {
    auto dx = x2 - x1;
    auto dy = y2 - y1;

    if (dx == 0 && dy == 0) {
        *std::bit_cast<sdl::Color *>(&surface.pixelData(x1, y1, 0, 4)) = color;
        return;
    }

    if (std::abs(dx) > std::abs(dy)) {
        auto di = dx > 0 ? 1 : -1;
        for (int x = x1; x != x2; x += di) {
            auto y = y1 + dy * (x - x1) / dx;
            *std::bit_cast<sdl::Color *>(&surface.pixelData(x, y, 0, 4)) =
                color;
        }
    }
    else {
        auto di = dy > 0 ? 1 : -1;
        for (int y = y1; y != y2; y += di) {
            auto x = x1 + dx * (y - y1) / dy;

            *std::bit_cast<sdl::Color *>(&surface.pixelData(x, y, 0, 4)) =
                color;
        }
    }
}
