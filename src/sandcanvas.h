#pragma once

#include "mrand.h"
#include "sdlpp/pixels.hpp"

#include <vector>
struct SandCanvas {
    struct SandPixel {
        enum Type {
            None,
            Water,
            Sand,
        };

        sdl::Color color = {};
        Type type = None;

        operator bool() const {
            return type != None;
        }
    };

    int _width;
    int _height;
    std::vector<SandPixel> _pixels;

    SandCanvas(int w, int h)
        : _width{w}
        , _height{h} {
        _pixels.resize(w * h);
    }

    auto &at(int x, int y) {
        if (x < 0 || x >= _width || y < 0 || y >= _height) {
            static SandPixel none;
            return none;
        }
        return _pixels[y * _width + x];
    }

    void update() {
        for (int y = _height - 1 - 1; y >= 0; --y) {
            for (int x = 1; x < _width - 1; ++x) {
                auto &pixel = _pixels[y * _width + x];
                if (pixel.type == SandPixel::None) {
                    continue;
                }
                auto &downPixel = at(x, y + 1);
                if (downPixel.type == SandPixel::None) {
                    downPixel = pixel;
                    pixel.type = SandPixel::None;
                    continue;
                }
                else if (downPixel.type < pixel.type) {
                    std::swap(pixel, downPixel);
                    continue;
                }
                else {
                    {
                        auto rx = (mrand(0, 1)) * 2 - 1;
                        if (auto &downRightPixel = at(x + rx, y + 1);
                            downRightPixel.type == SandPixel::None) {
                            downRightPixel = pixel;
                            pixel.type = SandPixel::None;
                            continue;
                        }
                        else if (auto &downLeftPixel = at(x - rx, y + 1);
                                 downLeftPixel.type == SandPixel::None) {
                            downLeftPixel = pixel;
                            pixel.type = SandPixel::None;
                            continue;
                        }
                    }
                    if (pixel.type == SandPixel::Water) {
                        auto rx = mrand(0, 1) * 2 - 1;
                        if (auto &downRight = at(x + rx, y);
                            downRight.type == SandPixel::None) {
                            downRight = pixel;
                            pixel.type = SandPixel::None;
                            continue;
                        }
                        else if (auto &downLeft = at(x - rx, y);
                                 downLeft.type == SandPixel::None) {
                            downLeft = pixel;
                            pixel.type = SandPixel::None;
                            continue;
                        }
                    }
                }
            }
        }
    }

    void randomInit() {
        for (int y = 100; y < _height; ++y) {
            for (int x = 0; x < _width; ++x) {
                auto &pixel = _pixels[y * _width + x];
                if (mrand(0, 100) > 50) {
                    pixel.type = SandPixel::Sand;
                    pixel.color = {0xd0, 0xf6, 0xf6, 255};
                }
                else {
                    pixel.type = SandPixel::None;
                    pixel.color = {0, 0, 0, 0};
                }
            }
        }
    }

    void createBox(SandPixel p, int bx, int by, int width, int height) {
        auto toX = std::min(_width, bx + width);
        auto toY = std::min(_height, by + height);

        for (auto y = std::max(0, by); y < toY; ++y) {
            for (auto x = std::max(0, bx); x < toX; ++x) {
                _pixels[y * _width + x] = p;
            }
        }
    }

    void draw(sdl::SurfaceView surface) {
        surface.lock();
        for (int y = 0; y < _height; ++y) {
            for (int x = 0; x < _width; ++x) {
                auto &pixel = _pixels[y * _width + x];
                if (pixel.type != SandPixel::None) {
                    for (int i = 0; i < 3; ++i) {
                        surface.pixelData(x, y, i, 4) = (&pixel.color.r)[i];
                    }
                }
                else {
                    for (int i = 0; i < 3; ++i) {
                        surface.pixelData(x, y, i, 4) = 0;
                    }
                }
            }
        }
        surface.unlock();
    }
};
