#pragma once

#include "sdlpp/surface.hpp"
#include <sstream>
#include <string>

constexpr auto tankGfxSrc = R"_(
   x
    xxxxx
xxxxxxxxxxxxx
x x x x x x x
 xxxxxxxxxxx
)_";

constexpr auto crossHairSrc = R"_(
x x x
  x
xx xx
  x
x x x
)_";

struct BitGraphics {
    int width = 0;
    int height = 0;

    sdl::Surface surface;

    BitGraphics(std::string_view src) {
        {
            auto ss = std::istringstream{std::string{src}};
            for (std::string line; std::getline(ss, line);) {
                width = std::max<int>(line.size(), width);
                ++height;
            }
        }

        surface = sdl::Surface::create(0, width, height, 32, 0, 0, 0, 0);
        surface.blendMode(SDL_BLENDMODE_BLEND);

        {
            int y = 0;
            auto ss = std::istringstream{std::string{src}};
            for (std::string line; std::getline(ss, line); ++y) {
                int x = 0;
                for (auto c : line) {
                    if (c == 'x') {
                        auto pixel = sdl::Color{255, 255, 255, 255};
                        for (int i = 0; i < 4; ++i) {
                            surface.pixelData(x, y, i, 4) = (&pixel.r)[i];
                        }
                    }
                    else {
                        surface.pixelData(x, y, 3, 4) = 0;
                    }
                    ++x;
                }
            }
        }
    }

    void draw(sdl::SurfaceView to, int x, int y, bool flipped = false) {
        // auto dstRect = sdl::Rect{x - width / 2, y - height / 2, width,
        // height};
        x -= width / 2;
        y -= height / 2;

        // to.blitScaled(surface, {}, dstRect);

        auto w = to->w;
        auto h = to->h;

        if (!flipped) {
            for (auto tx = 0; tx < width; ++tx) {
                for (auto ty = 0; ty < height; ++ty) {
                    auto screenX = x + tx;
                    auto screenY = y + ty;
                    if (screenX < 0 || screenX >= w || screenY < 0 ||
                        screenY >= h) {
                        continue;
                    }
                    auto pixel = &surface.pixelData(tx, ty, 0, 4);
                    auto dest = &to.pixelData(screenX, screenY, 0, 4);
                    if (pixel[3] == 0) {
                        continue;
                    }
                    for (int i = 0; i < 4; ++i) {
                        dest[i] = pixel[i];
                    }
                }
            }
        }
        else {
            for (auto tx = 0; tx < width; ++tx) {
                for (auto ty = 0; ty < height; ++ty) {
                    auto screenX = x + tx;
                    auto screenY = y + ty;
                    if (screenX < 0 || screenX >= w || screenY < 0 ||
                        screenY >= h) {
                        continue;
                    }
                    auto pixel = &surface.pixelData(width - 1 - tx, ty, 0, 4);
                    auto dest = &to.pixelData(screenX, screenY, 0, 4);
                    if (pixel[3] == 0) {
                        continue;
                    }
                    for (int i = 0; i < 4; ++i) {
                        dest[i] = pixel[i];
                    }
                }
            }
        }
    }
};

struct Resources {
    BitGraphics tank{tankGfxSrc};
    BitGraphics crossHair{crossHairSrc};
};
