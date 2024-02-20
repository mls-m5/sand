#pragma once

#include "controls.h"
#include "particle.h"
#include "projectile.h"
#include "resources.h"
#include "sandcanvas.h"
#include "sdlpp/surface.hpp"
#include "smoke.h"
#include "star.h"
#include "tank.h"
#include <vector>

struct GameplaySettings {
    bool wrapAround = true;
};

struct Game {
    SandCanvas _canvas;

    GameplaySettings _settings;

    std::vector<Tank> _tanks;
    std::vector<Projectile> _projectiles;
    std::vector<Particle> _particles;
    std::vector<Star> _stars;
    std::vector<Smoke> _smoke;

    Resources _res;

    Controls controls;

    Game(int width, int height);

    void update();

    void draw(sdl::SurfaceView surface);

    void fillBackground(sdl::SurfaceView surface);

    void explosion(int x, int y, int size);

    void addProjectile(Projectile);

    SandCanvas &canvas() {
        return _canvas;
    }

    Resources &res() {
        return _res;
    }

    GameplaySettings &settings() {
        return _settings;
    }

    bool isCollision(float x, float y, float size, Tank *ignore = nullptr);
};
