#include "smoke.h"
#include "game.h"
#include "mrand.h"
#include "sandcanvas.h"

void draw(sdl::SurfaceView surface, const std::vector<Smoke> &particles) {
    surface.lock();
    for (auto p : particles) {
        auto x = static_cast<int>(p.pos.x);
        auto y = static_cast<int>(p.pos.y);

        if (x < 0 || x >= surface->w || y < 0 || y >= surface->h) {
            continue;
        }
        auto *pixel = &surface.pixelData(x, y, 0, 4);

        auto a = p.color.a;
        auto b = 255 - a;

        pixel[0] = mix(p.color.r, a) + mix(pixel[0], b);
        pixel[1] = mix(p.color.g, a) + mix(pixel[1], b);
        pixel[2] = mix(p.color.b, a) + mix(pixel[2], b);
        pixel[3] = 255;
    }
    surface.unlock();
}

void Smoke::update(Game &game) {
    ++time;

    pos += vel;
    vel *= 0.84;

    vel.y += 0.02;
    vel.y -= 0.1 * heat;
    vel.x += mrandf(-.4f, .4f) * heat;

    heat *= mrandf(0.97, 0.99);

    color = {static_cast<uint8_t>(255 * heat * 0),
             static_cast<uint8_t>(255 * heat),
             static_cast<uint8_t>(255 * heat),
             static_cast<uint8_t>(255 * heat)};

    if (heat < 0.01) {
        isDead = true;
        return;
    }

    auto &pixel = game.canvas().at(pos.x, pos.y);
    if (pixel.type != SandCanvas::SandPixel::None ||
        pos.y >= game.canvas()._height - 1) {
        isDead = true;
    }
}
