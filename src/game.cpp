#include "game.h"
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

    _projectiles.erase(std::remove_if(_projectiles.begin(),
                                      _projectiles.end(),
                                      [](auto &proj) { return proj.isDead; }),
                       _projectiles.end());
}

void Game::draw(sdl::SurfaceView surface) {

    // Clear surface
    surface.fillRect({}, sdl::Color{});

    _canvas.draw(surface);
    for (auto &tank : _tanks) {
        tank.draw(surface, _res);
    }
    for (auto &proj : _projectiles) {
        proj.draw(surface, _res);
    }
}

void Game::explosion(int ex, int ey, int size) {
    for (auto y = ey - size; y < ey + size; y++) {
        for (auto x = ex - size; x < ex + size; x++) {
            if (x < 0 || x >= _canvas._width || y < 0 || y >= _canvas._height) {
                continue;
            }

            if (std::hypot(x - ex, y - ey) > size) {
                continue;
            }

            _canvas.at(x, y) = SandCanvas::SandPixel{
                {255, 0, 0, 255}, SandCanvas::SandPixel::None};
        }
    }
}

void Game::addProjectile(Projectile proj) {
    _projectiles.push_back(proj);
}
Game::Game(int width, int height)
    : _canvas{width, height} {
    _canvas.randomInit();
    _canvas.createBox(
        SandCanvas::SandPixel{{255, mrand(0, 100), mrand(0, 100), 255},
                              SandCanvas::SandPixel::Water},
        100,
        100,
        30,
        100);
    _canvas.createBox(
        SandCanvas::SandPixel{{255, 0, 0, 255}, SandCanvas::SandPixel::Water},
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
}
