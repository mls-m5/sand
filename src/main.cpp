#include "sdlpp/events.hpp"
#include "sdlpp/render.hpp"
#include "sdlpp/window.hpp"
#include <iostream>
#include <optional>
#include <thread>

int main(int argc, char **argv) {
    using namespace std::chrono_literals;
    auto window = sdl::Window{"sdl window",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              500,
                              500,
                              SDL_WINDOW_OPENGL};

    auto renderer = sdl::Renderer{window.get(), -1, SDL_RENDERER_ACCELERATED};

    if (!renderer) {
        std::cerr << "could not create renderer\n";
        return 1;
    }

    for (bool running = true; running;) {
        for (std::optional<sdl::Event> event; (event = sdl::pollEvent());) {
            if (event->type == SDL_QUIT) {
                running = false;
            }
        }

        renderer.drawColor({100, 0, 0, 255});
        renderer.clear();
        renderer.drawColor({100, 100, 100, 255});
        renderer.drawLine(0, 0, 100, 100);
        renderer.present();
    }

    return 0;
}
