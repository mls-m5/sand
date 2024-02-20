#include "tank.h"
#include "controls.h"
#include "draw.h"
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
        const auto chargeStep = 0.01f;
        if (game.controls.at(Controls::Fire).isNewPress()) {
            charge += chargeStep;
        }

        if (game.controls.at(Controls::Fire).isPressed() && charge) {
            charge += chargeStep;
            if (charge > 1) {
                charge = 1;
                charge = 0;
            }
        }

        if (game.controls.at(Controls::Fire).isNewRelease() && charge) {
            const auto multiplier = 10.f;
            game.addProjectile(Projectile{
                static_cast<float>(x),
                static_cast<float>(y),
                getV().x * charge * multiplier,
                getV().y * charge * multiplier,
                this,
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

    // Draw pipe
    auto len = 5;
    auto pipeEnd = Vecf{x + getV().x * len, y + getV().y * 5};
    drawLine(
        surface, x, y, pipeEnd.x, pipeEnd.y, sdl::Color{255, 255, 255, 255});

    if (charge) {
        drawLine(surface,
                 pipeEnd.x + getV().x * charge * 40,
                 pipeEnd.y + getV().y * charge * 40,
                 pipeEnd.x,
                 pipeEnd.y,
                 sdl::Color{0, 0, 255, 255});
        // for (int i = 0; i < charge * 40; ++i) {
        //     auto dx = std::cos(angle) * i;
        //     auto dy = -std::sin(angle) * i;
        //     auto x = this->x + dx * direction;
        //     auto y = this->y + dy;
        //     auto pixel = &surface.pixelData(x, y, 0, 4);
        //     pixel[0] = 0;
        //     pixel[1] = 0;
        //     pixel[2] = 255;
        //     pixel[3] = 255;
        // }
    }

    res.tank.draw(surface, x, y, direction == -1);
    auto v = getV();
    if (isActive) {
        res.crossHair.draw(surface, x + v.x * 40, y + v.y * 40);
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
    auto s = this->size + size;
    return dx * dx + dy * dy < s * s;
}
