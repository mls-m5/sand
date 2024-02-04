#include "sdlpp/events.hpp"
#include "sdlpp/pixels.hpp"
#include "sdlpp/surface.hpp"
#include "sdlpp/window.hpp"
#include <SDL2/SDL_events.h>
#include <iostream>
#include <optional>
#include <thread>
#include <vector>

struct SandCanvas {
    struct SandPixel {
        enum Type {
            None,
            Sand,
        };

        sdl::Color color = {};
        Type type = Sand;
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
                if (pixel.type != SandPixel::Sand) {
                    continue;
                }

                if (auto &downPixel = at(x, y + 1);
                    downPixel.type == SandPixel::None) {
                    downPixel = pixel;
                    pixel.type = SandPixel::None;
                }
                else {
                    {
                        auto rx = (rand() % 2) * 2 - 1;
                        if (auto &downPixel = at(x + rx, y + 1);
                            downPixel.type == SandPixel::None) {
                            downPixel = pixel;
                            pixel.type = SandPixel::None;
                            continue;
                        }
                        else if (auto &downPixel = at(x - rx, y + 1);
                                 downPixel.type == SandPixel::None) {
                            downPixel = pixel;
                            pixel.type = SandPixel::None;
                            continue;
                        }
                    }
                    if constexpr (false) { // Water
                        auto rx = (rand() % 2) * 2 - 1;
                        if (auto &downPixel = at(x + rx, y);
                            downPixel.type == SandPixel::None) {
                            downPixel = pixel;
                            pixel.type = SandPixel::None;
                            continue;
                        }
                        else if (auto &downPixel = at(x - rx, y);
                                 downPixel.type == SandPixel::None) {
                            downPixel = pixel;
                            pixel.type = SandPixel::None;
                            continue;
                        }
                    }
                }
            }
        }
    }

    void randomInit() {
        for (auto &pixel : _pixels) {
            if (rand() % 100 > 90) {
                pixel.type = SandPixel::Sand;
                pixel.color = {0xd0, 0xf6, 0xf6, 255};
            }
            else {
                pixel.type = SandPixel::None;
                pixel.color = {0, 0, 0, 0};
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

sdl::Surface createOffscreenSurface(int width, int height) {
    auto surface = sdl::Surface::create(0, width, height, 32, 0, 0, 0, 0);
    return surface;
}

void copySurface(sdl::SurfaceView src, sdl::SurfaceView dst) {
    auto srcRect = sdl::Rect{0, 0, src->w, src->h};
    // auto dstRect = sdl::Rect{0, 0, dst->w, dst->h};
    dst.blitScaled(src);
    // SDL_BlitSurface(src, &srcRect, dst, &dstRect);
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

    // auto canvasWidth = width / 4;
    // auto canvasHeight = height / 4;
    auto canvasWidth = 600;
    auto canvasHeight = 400;

    auto offscreenSurface = createOffscreenSurface(canvasWidth, canvasHeight);

    auto canvas = SandCanvas{canvasWidth, canvasHeight};
    canvas.randomInit();

    canvas.createBox(
        SandCanvas::SandPixel{{255, 0, 0, 255}, SandCanvas::SandPixel::Sand},
        100,
        100,
        10,
        100);

    int fps = 60;

    auto lastRenderedTime = std::chrono::high_resolution_clock::now();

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

        canvas.update();

        // canvas.draw(surface);
        canvas.draw(offscreenSurface);
        copySurface(offscreenSurface, surface);

        window.updateSurface();

        lastRenderedTime = std::chrono::high_resolution_clock::now();
    }

    return 0;
}
