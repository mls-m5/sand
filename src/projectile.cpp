#include "projectile.h"
#include "game.h"
#include "mrand.h"
#include "resources.h"

void Projectile::update(Game &game) {
    x += vx;
    y += vy;
    vy += 0.1;

    if (x < 0 || x >= game._canvas._width || y < 0 ||
        y >= game._canvas._height) {
        return;
    }

    auto &pixel = game._canvas.at(x, y);

    if (pixel) {
        game.explosion(x, y, 20);
        isDead = true;
    }
}

void Projectile::draw(sdl::SurfaceView surface, Resources &res) {
    res.crossHair.draw(surface, x, y);
}
