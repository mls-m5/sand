#include "tank.h"
#include "controls.h"
#include "game.h"
#include "projectile.h"

void Tank::update(Game &game) {
    // For 10 pixels in each direction

    auto &canvas = game.canvas();

    bool isOnGround = false;
    for (int i = -4; i < 4; ++i) {
        auto pixel = canvas.at(x, y + 3);
        if (pixel) {
            isOnGround = true;
        }
    }

    if (!isOnGround) {
        y += 1;
    }

    // if (mrand(0, 100) > 94) {
    if (isActive && game.controls.at(Controls::Fire).isNewPress()) {
        game.addProjectile(Projectile{
            static_cast<float>(x),
            static_cast<float>(y),
            getV().x * 4,
            getV().y * 4,
        });
    }
}

void Tank::draw(sdl::SurfaceView surface, Resources &res) {
    res.tank.draw(surface, x, y);
    auto v = getV();
    if (isActive) {
        res.crossHair.draw(surface, x + v.x * 20, y + v.y * 20);
    }
}
