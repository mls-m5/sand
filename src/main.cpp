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

    void update() {}

    void randomInit() {
        for (auto &pixel : _pixels) {
            if (rand() % 2 == 0) {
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
                if (pixel.type == SandPixel::Sand) {
                    surface.pixelData(x, y, 0, 4) = pixel.color.r;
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

        canvas.draw(surface);

        window.updateSurface();

        // renderer.drawColor({100, 0, 0, 255});
        // renderer.clear();
        // renderer.drawColor({100, 100, 100, 255});
        // renderer.drawLine(0, 0, 100, 100);
        // renderer.present();
    }

    return 0;
}
