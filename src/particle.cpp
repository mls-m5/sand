#include "particle.h"
#include "game.h"
#include "sandcanvas.h"
#include <cstddef>

void Particle::update(Game &game) {
    pos += vel;
    vel.y += 0.1;

    auto &pixel = game._canvas.at(pos.x, pos.y);

    if (pixel.type != SandCanvas::SandPixel::None) {
        for (int y = pos.y; y > 0; --y) {
            auto &np = game._canvas.at(pos.x, pos.y);
            game.canvas().updatePixel(pos.x, y, np);
        }
        isDead = true;
    }
}

void drawPixels(sdl::SurfaceView surface,
                const std::vector<Particle> &particles) {
    /// sdl::SurfaceVIew is a SDL_Surface
    surface.lock();
    for (auto p : particles) {

        // for (size_t i = 0; i < 4; ++i) {
        //     surface.pixelData(p.pos.x, p.pos.y, i, 4) = (&p.data.color.r)[i];
        // }
        auto *pixel = &surface.pixelData(p.pos.x, p.pos.y, 0, 4);
        pixel[0] = p.data.color.r;
        pixel[1] = p.data.color.g;
        pixel[2] = p.data.color.b;
        pixel[3] = 255;
    }
    surface.unlock();
}
