#include "sdlpp/events.hpp"
#include "sdlpp/pixels.hpp"
#include "sdlpp/surface.hpp"
#include "sdlpp/window.hpp"
#include <SDL2/SDL_blendmode.h>
#include <SDL2/SDL_events.h>
#include <iostream>
#include <optional>
#include <random>
#include <sstream>
#include <thread>
#include <vector>

auto tankGfxSrc = R"_(
   x
    xxxxx
xxxxxxxxxxxxx
x x x x x x x
 xxxxxxxxxxx
)_";

auto randomGenerator = std::mt19937{std::random_device{}()};

int mrand(int min, int max) {
    return std::uniform_int_distribution<int>{min, max}(randomGenerator);
}

struct BitGraphics {
    int width = 0;
    int height = 0;

    sdl::Surface surface;

    BitGraphics(std::string_view src) {
        {
            auto ss = std::istringstream{tankGfxSrc};
            for (std::string line; std::getline(ss, line);) {
                width = std::max<int>(line.size(), width);
                ++height;
            }
        }

        surface = sdl::Surface::create(0, width, height, 32, 0, 0, 0, 0);
        surface.blendMode(SDL_BLENDMODE_BLEND);

        {
            int y = 0;
            auto ss = std::istringstream{tankGfxSrc};
            for (std::string line; std::getline(ss, line); ++y) {
                int x = 0;
                for (auto c : line) {
                    if (c == 'x') {
                        auto pixel = sdl::Color{255, 255, 255, 255};
                        for (int i = 0; i < 3; ++i) {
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

    void draw(sdl::SurfaceView to, int x, int y) {
        auto dstRect = sdl::Rect{x, y, width, height};

        to.blitScaled(surface, {}, dstRect);
    }
};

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
                if (mrand(0, 100) > 90) {
                    pixel.type = SandPixel::Sand;
                    pixel.color = {0xd0, 0xf6, 0xf6, 255};
                }
                else {
                    pixel.type = SandPixel::None;
                    pixel.color = {0, 0, 0, 0};
                }
            }
        }

        // for (auto &pixel : _pixels) {
        //     if (rand() % 100 > 90) {
        //         pixel.type = SandPixel::Sand;
        //         pixel.color = {0xd0, 0xf6, 0xf6, 255};
        //     }
        //     else {
        //         pixel.type = SandPixel::None;
        //         pixel.color = {0, 0, 0, 0};
        //     }
        // }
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

struct Tank {
    int x = 0;
    int y = 0;
    int hp = 100;

    void update(SandCanvas &canvas) {
        // For 10 pixels in each direction

        bool isOnGround = false;
        for (int i = -4; i < 4; ++i) {
            auto pixel = canvas.at(x, y);
            if (pixel) {
                isOnGround = true;
            }
        }

        if (!isOnGround) {
            y += 1;
        }
    }

    void draw(sdl::SurfaceView surface, BitGraphics &tankGfx) {
        tankGfx.draw(surface, x - tankGfx.width, y - tankGfx.height);
    }
};

struct Game {
    SandCanvas _canvas;

    std::vector<Tank> _tanks;

    BitGraphics _tankGfx{tankGfxSrc};

    Game(int width, int height)
        : _canvas{width, height} {
        _canvas.randomInit();
        _canvas.createBox(SandCanvas::SandPixel{{255, 0, 0, 255},
                                                SandCanvas::SandPixel::Water},
                          100,
                          100,
                          10,
                          100);

        _tanks.resize(2);

        for (auto &tank : _tanks) {
            tank.x = rand() % width;
            tank.y = 0;
        }
    }

    void update() {
        _canvas.update();

        for (auto &tank : _tanks) {
            tank.update(_canvas);
        }
    }

    void draw(sdl::SurfaceView surface) {
        _canvas.draw(surface);
        for (auto &tank : _tanks) {
            tank.draw(surface, _tankGfx);
        }
    }
};

sdl::Surface createOffscreenSurface(int width, int height) {
    auto surface = sdl::Surface::create(0, width, height, 32, 0, 0, 0, 0);
    return surface;
}

int main(int argc, char **argv) {
    int width = 800;
    int height = 400;

    using namespace std::chrono_literals;
    auto window = sdl::Window{"sdl window",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              width,
                              height,
                              SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE};

    auto surface = window.surface();

    auto canvasWidth = 600;
    auto canvasHeight = 400;

    auto offscreenSurface = createOffscreenSurface(canvasWidth, canvasHeight);

    auto game = Game{canvasWidth, canvasHeight};

    auto lastRenderedTime = std::chrono::high_resolution_clock::now();

    auto tank = BitGraphics{tankGfxSrc};

    for (bool running = true; running;) {
        auto ms =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::high_resolution_clock::now() - lastRenderedTime) -
            16ms;

        if (ms < 0ms) {
            std::this_thread::sleep_for(ms);
        }

        for (std::optional<sdl::Event> event; (event = sdl::pollEvent());) {
            switch (event->type) {
            case SDL_QUIT:
                running = false;
                break;
            case SDL_WINDOWEVENT:
                if (event->window.event == SDL_WINDOWEVENT_RESIZED) {
                    surface = window.surface();
                }
                break;
            }
        }

        game.update();

        game.draw(offscreenSurface);
        tank.draw(offscreenSurface, 10, 10);

        // Draw the scaled down surface to the screen
        surface.blitScaled(offscreenSurface);
        window.updateSurface();

        lastRenderedTime = std::chrono::high_resolution_clock::now();
    }

    return 0;
}
