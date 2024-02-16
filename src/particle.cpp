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

        game.canvas().forceInsertPixel(data, pos.x, pos.y);
        isDead = true;
    }
}

void draw(sdl::SurfaceView surface, const std::vector<Particle> &particles) {
    surface.lock();
    for (auto p : particles) {
        auto *pixel = &surface.pixelData(p.pos.x, p.pos.y, 0, 4);
        pixel[0] = p.data.color.r;
        pixel[1] = p.data.color.g;
        pixel[2] = p.data.color.b;
        pixel[3] = 255;
    }
    surface.unlock();
}
