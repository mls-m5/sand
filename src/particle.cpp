#include "particle.h"
#include "game.h"
#include "sandcanvas.h"
#include <cstddef>

void Particle::update(Game &game) {
    pos += vel;
    vel.y += 0.1;

    auto &pixel = game._canvas.at(pos.x, pos.y);

    if (pixel.type != SandCanvas::SandPixel::None ||
        pos.y >= game._canvas._height - 1) {
        auto r = mrand(-1, 1);

        // for (int y = pos.y; y > 0; --y) {
        //     auto &np = game.canvas().at(pos.x + r, y);
        //     if (np.type == SandCanvas::SandPixel::None) {
        //         np = data;
        //         pos.y = y;
        //         break;
        //     }
        // }

        game.canvas().forceInsertPixel(data, pos.x, pos.y);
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
