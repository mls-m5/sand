#include "game.h"
#include "mrand.h"
#include "sandcanvas.h"
#include "sdlpp/pixels.hpp"
#include <algorithm>

void Game::update() {
    _canvas.update();

    for (auto &tank : _tanks) {
        tank.update(*this);
    }

    for (auto &proj : _projectiles) {
        proj.update(*this);
    }

    for (auto &p : _particles) {
        p.update(*this);
    }

    for (auto &s : _smoke) {
        s.update(*this);
    }

    _tanks.erase(std::remove_if(_tanks.begin(),
                                _tanks.end(),
                                [](auto &tank) { return tank.isDead; }),
                 _tanks.end());

    _projectiles.erase(std::remove_if(_projectiles.begin(),
                                      _projectiles.end(),
                                      [](auto &proj) { return proj.isDead; }),
                       _projectiles.end());

    _particles.erase(std::remove_if(_particles.begin(),
                                    _particles.end(),
                                    [](auto &p) { return p.isDead; }),
                     _particles.end());

    _smoke.erase(std::remove_if(_smoke.begin(),
                                _smoke.end(),
                                [](auto &s) { return s.isDead; }),
                 _smoke.end());
}

void Game::fillBackground(sdl::SurfaceView surface) {
    for (size_t y = 0; y < surface->h; ++y) {
        for (size_t x = 0; x < surface->w; ++x) {
            auto *pixel = &surface.pixelData(x, y, 0, 4);
            pixel[0] = 0;
            pixel[1] = 0;
            pixel[2] = 100 * y / surface->h;
            pixel[3] = 255;
        }
    }
}

void Game::draw(sdl::SurfaceView surface) {

    // Clear surface
    // surface.fillRect({}, sdl::Color{});
    fillBackground(surface);

    for (auto &star : _stars) {
        star.draw(surface, *this);
    }

    _canvas.draw(surface);
    for (auto &tank : _tanks) {
        tank.draw(surface, _res);
    }
    for (auto &proj : _projectiles) {
        proj.draw(surface, _res);
    }

    ::draw(surface, _particles);
    ::draw(surface, _smoke);
}

void Game::explosion(int ex, int ey, int size) {
    struct ExplosionSettings {
        int smokeFromAir = 90;
        int smokeFromDirt = 99;
        int dirtPercistance = 90;
        float directionDirtAmount = 1;
        float randomDirtAmound = .1;
        float verticalDirtVelocity = -2;

        float smokeDirVelocity = -4;
        float randomSmokeVelocity = 1;
        float verticalSmokeVelocity = -2;
    };

    auto settings = ExplosionSettings{};

    for (auto &tank : _tanks) {
        if (tank.isCollision(ex, ey, size)) {
            tank.damage(*this, 50);
        }
    }

    for (auto y = ey - size; y < ey + size; y++) {
        // for (auto y = ey + size; y > ey - size; y--) {
        for (auto x = ex - size; x < ex + size; x++) {
            if (x < 0 || x >= _canvas._width || y < 0 || y >= _canvas._height) {
                continue;
            }

            auto dx = x - ex;
            auto dy = y - ey;
            auto d = std::hypot(dx, dy);
            if (d > size) {
                continue;
            }

            auto nx = dx / d;
            auto ny = dy / d;

            auto &pixel = _canvas.at(x, y);

            if (mrand(0, 100) <
                (pixel ? settings.smokeFromDirt : settings.smokeFromAir)) {
                Smoke s;
                s.pos.x = x;
                s.pos.y = y;

                s.vel.x = nrandf(0, settings.randomSmokeVelocity) +
                          nx * settings.smokeDirVelocity;
                s.vel.y = settings.verticalSmokeVelocity +
                          nrandf(0, settings.randomSmokeVelocity) * ny *
                              settings.smokeDirVelocity;

                s.color = {255, 255, 255, 255};
                _smoke.push_back(s);
            }

            if (pixel.type == SandCanvas::SandPixel::None) {
                continue;
            }

            if (mrand(0, 100) <
                settings.dirtPercistance) { // TODO: This should be configurable
                                            // by weapon
                Particle p;
                p.data = pixel;
                p.pos.x = x;
                p.pos.y = y;
                // p.vel.x = mrandf(-1, 1);
                // p.vel.y = mrandf(-4, 1);
                p.vel.x = nrandf(0, settings.randomDirtAmound) +
                          nx * settings.directionDirtAmount;
                p.vel.y = +settings.verticalDirtVelocity +
                          nrandf(0, settings.directionDirtAmount) +
                          ny * settings.directionDirtAmount;

                if (pixel.type == SandCanvas::SandPixel::Sand) {
                    p.data.color.r /= 1.1;
                    p.data.color.g /= 1.1;
                    p.data.color.b /= 1.1;
                }
                _particles.push_back(p);
            }

            pixel = SandCanvas::SandPixel{{255, 0, 0, 255},
                                          SandCanvas::SandPixel::None};
        }
    }
}

void Game::addProjectile(Projectile proj) {
    _projectiles.push_back(proj);
}

bool Game::isCollision(float x, float y, float size, Tank *ignore) {
    for (auto &tank : _tanks) {
        if (&tank == ignore) {
            continue;
        }
        if (tank.isCollision(x, y, size)) {
            return true;
        }
    }
    return false;
}

Game::Game(int width, int height)
    : _canvas{width, height} {
    _canvas.randomInit();
    _canvas.createBox(
        SandCanvas::SandPixel{
            {255, mrand<uint8_t>(100, 200), mrand<uint8_t>(100, 200), 70},
            SandCanvas::SandPixel::Water},
        100,
        100,
        30,
        100);
    _canvas.createBox(
        SandCanvas::SandPixel{{255, 0, 0, 100}, SandCanvas::SandPixel::Water},
        400,
        100,
        30,
        100);

    _tanks.resize(2);

    for (auto &tank : _tanks) {
        tank.x = rand() % width;
        tank.y = 0;
    }

    _tanks.back().isActive = true;

    for (int i = 0; i < 100; ++i) {
        _stars.push_back({
            {mrand(0, width), mrand(0, height)},
            mrand(0, 3),
            Color{mrand<uint8_t>(100, 150),
                  mrand<uint8_t>(100, 150),
                  mrand<uint8_t>(100, 150),
                  255},
        });
    }
}
