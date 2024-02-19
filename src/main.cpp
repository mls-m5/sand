
#include "game.h"
#include "menu.h"
#include "sdlpp/events.hpp"
#include "sdlpp/surface.hpp"
#include "sdlpp/window.hpp"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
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

    auto game = std::make_unique<Game>(canvasWidth, canvasHeight);

    auto lastRenderedTime = std::chrono::high_resolution_clock::now();

    auto getControlEnum = [](SDL_Keycode key) -> std::optional<Controls::Key> {
        switch (key) {
        case SDLK_SPACE:
            return Controls::Key::Fire;
        case SDLK_LEFT:
            return Controls::Key::Left;
        case SDLK_RIGHT:
            return Controls::Key::Right;
        case SDLK_UP:
            return Controls::Key::Up;
        case SDLK_DOWN:
            return Controls::Key::Down;
        default:
            return {};
        }
    };

    auto layout = Layout{};
    // layout._visible = false;
    setupGui(layout);

    for (bool running = true; running;) {
        auto frameDuration =
            std::chrono::high_resolution_clock::now() - lastRenderedTime;
        auto ms = 16ms - frameDuration;
        lastRenderedTime = std::chrono::high_resolution_clock::now();

        if (ms > 0ms) {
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
                if (event->key.keysym.sym == SDLK_F2) {
                    game = std::make_unique<Game>(canvasWidth, canvasHeight);
                }
                if (auto c = getControlEnum(event->key.keysym.sym)) {
                    if (game) {
                        game->controls.setKey(*c, true);
                    }
                }

                break;
            case SDL_KEYUP:
                if (auto c = getControlEnum(event->key.keysym.sym)) {
                    if (game) {
                        game->controls.setKey(*c, false);
                    }
                }
                break;
            case SDL_MOUSEBUTTONDOWN: {
                auto dims = window.size();
                event->button.x = event->button.x * canvasWidth / dims.w;
                event->button.y = event->button.y * canvasHeight / dims.h;
                layout.mouseDown(event->button);
            }
            }
        }

        if (game) {
            game->update();
            game->draw(offscreenSurface);
        }

        layout.draw(offscreenSurface);

        // Draw the scaled down surface to the screen
        surface.blitScaled(offscreenSurface);
        window.updateSurface();
    }

    return 0;
}
