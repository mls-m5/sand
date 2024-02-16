#include "star.h"
#include "game.h"
#include "resources.h"

void Star::draw(sdl::SurfaceView surface, Game &game) {
    game.res().stars.at(index)->draw(
        surface, pos.x, pos.y, true, Color{100, 100, 100});
}
