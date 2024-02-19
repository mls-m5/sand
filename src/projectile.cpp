#include "projectile.h"
#include "game.h"
#include "resources.h"
#include "sandcanvas.h"

void Projectile::update(Game &game) {
    x += vx;
    y += vy;
    vy += 0.1;

    if (x < 0 || x >= game._canvas._width || y < 0) {
        isDead = true;
        return;
    }

    auto &pixel = game._canvas.at(x, y);

    if (pixel.matches(settings.hitType) || y >= game.canvas().height() - 1) {
        game.explosion(x, y, 30 / 3);
        isDead = true;
    }
    else if (pixel == SandCanvas::SandPixel::Water) {
        vx *= 0.8;
        vy *= 0.8;
    }
}

void Projectile::draw(sdl::SurfaceView surface, Resources &res) {
    res.crossHair.draw(surface, x, y);
}
