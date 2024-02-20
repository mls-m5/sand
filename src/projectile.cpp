#include "projectile.h"
#include "game.h"
#include "resources.h"
#include "sandcanvas.h"

void Projectile::update(Game &game) {
    if (isDead) {
        return;
    }
    x += vx;
    y += vy;
    vy += 0.1;

    if (y < 1) {
        return;
    }

    if (y >= game.canvas().height()) {
        isDead = true;
        return;
    }

    if (x >= game.canvas().width() || x < 0) {
        if (!game.settings().wrapAround) {
            isDead = true;
            return;
        }
        x = std::fmod(x + game.canvas().width(), game.canvas().width());
    }

    auto &pixel = game.canvas().at(x, y);

    auto isHit = false;

    if (pixel.matches(settings.hitType) || y >= game.canvas().height() - 1) {
        isHit = true;
    }
    else if (game.isCollision(x, y, size, source)) {
        isHit = true;
    }

    if (isHit) {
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
