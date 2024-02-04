
#include "game.h"
#include "sdlpp/events.hpp"
#include "sdlpp/surface.hpp"
#include "sdlpp/window.hpp"
#include <SDL2/SDL_events.h>
#include <chrono>
#include <thread>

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

            case SDL_KEYDOWN:
                game.controls.isSpace = true;
                break;
            case SDL_KEYUP:
                game.controls.isSpace = false;
                break;
            }
        }

        game.update();

        game.draw(offscreenSurface);

        // Draw the scaled down surface to the screen
        surface.blitScaled(offscreenSurface);
        window.updateSurface();

        lastRenderedTime = std::chrono::high_resolution_clock::now();
    }

    return 0;
}
