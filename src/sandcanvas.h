#pragma once

#include "mrand.h"
#include "sdlpp/pixels.hpp"
#include "sdlpp/surface.hpp"

#include <type_traits>
#include <vector>
struct SandCanvas {
    struct SandPixel {
        enum Type {
            None = 0,
            Water = 1 << 0,
            Sand = 1 << 1,
        };

        sdl::Color color = {};
        Type type = None;

        operator bool() const {
            return type != None;
        }

        bool matches(Type otherType) const {
            return this->type & otherType;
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

    void updatePixel(int x, int y, SandPixel p) {
        auto &pixel = _pixels[y * _width + x];
        if (pixel.type == SandPixel::None) {
            return;
        }
        auto &downPixel = at(x, y + 1);
        if (downPixel.type == SandPixel::None) {
            downPixel = pixel;
            pixel.type = SandPixel::None;
            return;
        }
        else if (downPixel.type < pixel.type) {
            std::swap(pixel, downPixel);
            return;
        }
        else {
            {
                auto rx = (mrand(0, 1)) * 2 - 1;
                if (auto &downRightPixel = at(x + rx, y + 1);
                    downRightPixel.type == SandPixel::None) {
                    downRightPixel = pixel;
                    pixel.type = SandPixel::None;
                    return;
                }
                else if (auto &downLeftPixel = at(x - rx, y + 1);
                         downLeftPixel.type == SandPixel::None) {
                    downLeftPixel = pixel;
                    pixel.type = SandPixel::None;
                    return;
                }
            }
            if (pixel.type == SandPixel::Water) {
                auto rx = mrand(0, 1) * 2 - 1;
                if (auto &downRight = at(x + rx, y);
                    downRight.type == SandPixel::None ||
                    downRight.type == SandPixel::Water) {
                    // downRight = pixel;
                    // pixel.type = SandPixel::None;
                    std::swap(pixel, downRight);
                    return;
                }
                else if (auto &downLeft = at(x - rx, y);
                         downLeft.type == SandPixel::None ||
                         downLeft.type == SandPixel::Water) {
                    // downLeft = pixel;
                    // pixel.type = SandPixel::None;
                    std::swap(pixel, downLeft);
                    return;
                }
            }
        }
    }

    void update() {
        if (mrand(0, 100) % 2 == 0) {
            for (int y = _height - 1 - 1; y >= 0; --y) {
                for (int x = 0; x < _width; ++x) {
                    updatePixel(x, y, _pixels[y * _width + x]);
                }
            }
        }
        else {
            for (int y = _height - 1 - 1; y >= 0; --y) {
                for (int x = _width - 1 - 1; x >= 0; --x) {
                    updatePixel(x, y, _pixels[y * _width + x]);
                }
            }
        }

        // if (mrand(0, 2) > 0) {

        // }
        // else {

        // }
        // for (int y = _height - 1 - 1; y >= 0; --y) {
        //     for (int x = 1; x < _width - 1; ++x) {
        //         updatePixel(x, y, _pixels[y * _width + x]);
        //     }
        // }
        // for (int y = _height - 1 - 1; y >= 0; --y) {
        //     for (int x = _width - 1 - 1; x >= 0; --x) {
        //         updatePixel(x, y, _pixels[y * _width + x]);
        //     }
        // }
    }

    void randomInit() {
        for (int y = 100; y < _height; ++y) {
            for (int x = 0; x < _width; ++x) {
                auto &pixel = _pixels[y * _width + x];
                if (mrand(0, 100) > 50) {
                    pixel.type = SandPixel::Sand;
                    pixel.color = {mrand<uint8_t>(0xe0, 0xff),
                                   mrand<uint8_t>(0xe6, 0xff),
                                   mrand<uint8_t>(0xe6, 0xff),
                                   255};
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
                // else {
                //     for (int i = 0; i < 3; ++i) {
                //         surface.pixelData(x, y, i, 4) = 0;
                //     }
                // }
            }
        }
        surface.unlock();
    }

    bool isInside(int x, int y) const {
        return x >= 0 && x < _width && y >= 0 && y < _height;
    }

    /// Push everything above up
    void forceInsertPixel(SandPixel p, int x, int y) {
        if (!isInside(x, y)) {
            return;
        }

        auto &pixel = at(x, y);
        if (!pixel) {
            pixel = p;
            return;
        }

        auto tx = x;
        for (int ty = y; ty >= 0; --ty) {
            auto &np = at(tx, ty);
            if (!np) {
                np = p;
                break;
            }
            tx += mrand(-1, 1);
            tx = std::max(0, tx);
            tx = std::min(_width - 1, tx);

            std::swap(pixel, np);
        }
    }
};
