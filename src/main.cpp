#include "sdlpp/events.hpp"
#include "sdlpp/pixels.hpp"
#include "sdlpp/surface.hpp"
#include "sdlpp/window.hpp"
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

    void update() {
        for (int y = _height - 1 - 1; y >= 0; --y) {
            for (int x = 0; x < _width; ++x) {
                auto &pixel = _pixels[y * _width + x];
                if (pixel.type != SandPixel::Sand) {
                    continue;
                }

                auto &downPixel = _pixels[(y + 1) * _width + x];
                if (downPixel.type == SandPixel::None) {
                    downPixel = pixel;
                    pixel.type = SandPixel::None;
                    pixel.color = {};
                }
            }
        }
    }

    void randomInit() {
        for (auto &pixel : _pixels) {
            if (rand() % 100 > 90) {
                pixel.type = SandPixel::Sand;
                pixel.color = {255, 255, 255, 255};
            }
            else {
                pixel.type = SandPixel::None;
                pixel.color = {0, 0, 0, 0};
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
                        surface.pixelData(x, y, 0, 4) = pixel.color.r;
                    }
                }
                else {
                    for (int i = 0; i < 3; ++i) {
                        surface.pixelData(x, y, 0, 4) = 0;
                    }
                }
            }
        }
        surface.unlock();
    }
};

int main(int argc, char **argv) {

    int width = 500;
    int height = 500;

    using namespace std::chrono_literals;
    auto window = sdl::Window{"sdl window",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              width,
                              height,
                              SDL_WINDOW_OPENGL};

    auto surface = window.surface();

    auto canvas = SandCanvas{width, height};
    canvas.randomInit();

    for (bool running = true; running;) {
        for (std::optional<sdl::Event> event; (event = sdl::pollEvent());) {
            if (event->type == SDL_QUIT) {
                running = false;
            }
        }

        canvas.update();

        canvas.draw(surface);

        window.updateSurface();
    }

    return 0;
}
