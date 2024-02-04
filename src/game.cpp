#include "game.h"

void Game::update() {
    _canvas.update();

    for (auto &tank : _tanks) {
        tank.update(_canvas);
    }
}

void Game::draw(sdl::SurfaceView surface) {
    _canvas.draw(surface);
    for (auto &tank : _tanks) {
        tank.draw(surface, _res);
    }
}
