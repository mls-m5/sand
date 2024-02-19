#include "tank.h"
#include "controls.h"
#include "game.h"
#include "projectile.h"

void Tank::update(Game &game) {
    // For 10 pixels in each direction

    auto &canvas = game.canvas();

    bool isOnGround = false;
    for (int ty = -4; ty < 1; ++ty) {
        for (int i = -4; i < 4; ++i) {
            auto pixel = canvas.at(x, y + 3 + ty);
            if (pixel.matches(settings.groundType)) {
                // if (pixel) {
                y += ty;
                isOnGround = true;
                ty = 1000; // Break outer loop
                break;
            }
        }
    }

    if (!isOnGround) {
        y += 1;
    }

    if (y < 30) {
        y = 30;
    }

    if (isActive) {
        if (game.controls.at(Controls::Fire).isPressed()) {
            charge += 0.1;
        }

        if (game.controls.at(Controls::Fire).isNewRelease()) {
            game.addProjectile(Projectile{
                static_cast<float>(x),
                static_cast<float>(y),
                getV().x * charge,
                getV().y * charge,
            });
            charge = 0;
        }

        if (game.controls.at(Controls::Left).isPressed()) {
            direction = -1;
            x -= 1;
        }
        if (game.controls.at(Controls::Right).isPressed()) {
            direction = 1;
            x += 1;
        }

        if (game.controls.at(Controls::Up).isPressed()) {
            angle += 0.01;
        }
        if (game.controls.at(Controls::Down).isPressed()) {
            angle -= 0.01;
        }
    }
}

void Tank::draw(sdl::SurfaceView surface, Resources &res) {
    res.tank.draw(surface, x, y, direction == -1);
    auto v = getV();
    if (isActive) {
        res.crossHair.draw(surface, x + v.x * 20, y + v.y * 20);
    }
}

void Tank::damage(Game &game, int amount) {
    if (isDead) {
        return;
    }
    hp -= amount;
    if (hp <= 0) {
        isActive = false;
        isDead = true;
        game.explosion(x, y, 80);
    }
}

bool Tank::isCollision(float x, float y, float size) {
    if (isDead) {
        return false;
    }
    auto dx = x - this->x;
    auto dy = y - this->y;
    return dx * dx + dy * dy < size * size;
}
