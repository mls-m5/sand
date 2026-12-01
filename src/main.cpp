
#include "game.h"
#include "menu.h"
#include "sdlpp/events.hpp"
#include "sdlpp/surface.hpp"
#include "sdlpp/window.hpp"
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <chrono>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <thread>
#if __has_include(<emscripten.h>)
#include <emscripten.h>
#endif

sdl::Surface createOffscreenSurface(int width, int height) {
    auto surface = sdl::Surface::create(0, width, height, 32, 0, 0, 0, 0);
    return surface;
}

struct App {

    int width = 800;
    int height = 400;

    sdl::Window window{"sdl window",
                       SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED,
                       width,
                       height,
#ifdef __EMSCRIPTEN__
                       // The page scales the canvas with CSS (on the GPU);
                       // a resizable window would make SDL scale it on the CPU
                       0};
#else
                       SDL_WINDOW_RESIZABLE};
#endif

    sdl::SurfaceView surface = window.surface();

    int canvasWidth = 600;
    int canvasHeight = 400;

    sdl::Surface offscreenSurface =
        createOffscreenSurface(canvasWidth, canvasHeight);

    std::unique_ptr<Game> game =
        std::make_unique<Game>(canvasWidth, canvasHeight);

    static auto getControlEnum(SDL_Keycode key)
        -> std::optional<Controls::Key> {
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

    Layout layout;

    App() {
        if (!offscreenSurface || !surface->w) {
            std::cout << "screen surface could not be created" << std::endl;
            throw std::runtime_error{"Could not create screen surface"};
        }

        setupGui(layout);
    }

    bool running = true;

    /// steps: how many game steps (of 1/60 s) to run before drawing
    void update(int steps = 1) {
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
            for (int i = 0; i < steps; ++i) {
                game->update();
            }
            game->draw(offscreenSurface);
        }

        // layout.draw(offscreenSurface);

        // Draw the scaled down surface to the screen
        surface.blitScaled(offscreenSurface);
        window.updateSurface();
    }
};

void mainLoop(std::unique_ptr<App> app) {
#ifdef __EMSCRIPTEN__

    // The browser calls this once per screen refresh, which can be 120 Hz or
    // more. The game runs at a fixed 60 steps a second so that it neither
    // speeds up nor uses more CPU on such screens.
    auto loop = +[](void *data) {
        constexpr auto stepTime = 1000.0 / 60.0;
        static auto last = emscripten_get_now();
        static auto lag = 0.0;
        auto now = emscripten_get_now();
        lag = std::min(lag + (now - last), 4 * stepTime);
        last = now;
        auto steps = static_cast<int>(lag / stepTime);
        if (steps == 0) {
            return;
        }
        lag -= steps * stepTime;
        static_cast<App *>(data)->update(steps);
    };

    emscripten_set_main_loop_arg(loop, static_cast<void *>(app.get()), 0, 1);

    app.release();

#else
    using namespace std::chrono_literals;
    auto lastRenderedTime = std::chrono::high_resolution_clock::now();
    for (; app->running;) {
        auto frameDuration =
            std::chrono::high_resolution_clock::now() - lastRenderedTime;
        auto ms = 16ms - frameDuration;
        lastRenderedTime = std::chrono::high_resolution_clock::now();

        if (ms > 0ms) {
            std::this_thread::sleep_for(ms);
        }

        app->update();
    }
#endif
}

int main(int argc, char **argv) {
    auto app = std::make_unique<App>();

    mainLoop(std::move(app));

    return 0;
}
