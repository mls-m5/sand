#pragma once

#include "sdlpp/surface.hpp"
#include <SDL2/SDL_events.h>
#include <array>
#include <cmath>
#include <functional>
#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <memory>
#include <vector>

struct View {
    virtual ~View() = default;
    virtual void draw(sdl::SurfaceView surface) = 0;

    virtual bool mouseDown(SDL_MouseButtonEvent &event) = 0;
    // virtual bool mouseUp(SDL_MouseButtonEvent &event) = 0;
};

// struct AnimationBase {
//     virtual ~AnimationBase() = default;
// };

template <typename T>
struct Animation /*: AnimationBase*/ {
    float t = 0;
    T from;
    T to;
    float delay = 0;

    T lerp() {
        auto res = T{};

        auto a = from.get();
        auto b = to.get();

        auto r = res.get();
        for (size_t i = 0; i < a.size(); ++i) {
            *r.at(i) = std::lerp<float>(*a.at(i), *b.at(i), t);
        }

        return res;
    }

    void step(float dt) {
        if (delay > 0) {
            delay -= dt;
            return;
        }
        t += dt;

        if (t > 1) {
            t = 1;
        }
    }

    bool done() {
        return this->t > 1;
    }
};

void drawRect(sdl::SurfaceView surface,
              int x,
              int y,
              int width,
              int height,
              sdl::Color color) {
    auto rect = sdl::Rect{x, y, width, height};
    surface.fillRect(rect, color);
}

void drawRect(sdl::SurfaceView surface,
              int x,
              int y,
              int width,
              int height,
              glm::vec4 color) {
    auto rect = sdl::Rect{x, y, width, height};
    auto i = glm::u8vec4{color};
    surface.fillRect(rect, {i.r, i.g, i.b, i.a});
}

struct Button : public View {
    struct State {
        float x = 0;
        float y = 0;
        float width = 100;
        float height = 100;

        glm::vec4 color = {0, 0, 0, 255};
        glm::vec4 borderColor = {255, 255, 255, 255};

        sdl::Color sdlColor() const {
            auto ucolor = glm::u8vec4{color};
            return sdl::Color{
                ucolor.r,
                ucolor.g,
                ucolor.b,
                ucolor.a,
            };
        }

        auto get() {
            return std::array{
                &x,
                &y,
                &width,
                &height,
                &color.r,
                &color.g,
                &color.b,
                &color.a,
                &borderColor.r,
                &borderColor.g,
                &borderColor.b,
                &borderColor.a,
            };
        }

        State &position(int x, int y) {
            this->x = x;
            this->y = y;
            return *this;
        }

        State &size(int width, int height) {
            this->width = width;
            this->height = height;
            return *this;
        }
    };

    std::shared_ptr<Animation<State>> _animation;
    State _state; // When not animatied
    Button() = default;

    std::function<void()> _onClick;

    template <typename F>
    void onClick(F &&f) {
        _onClick = std::forward<F>(f);
    }

    void animation(std::shared_ptr<Animation<State>> animation) {
        _animation = animation;
    }

    void draw(sdl::SurfaceView surface) override {
        auto state = _state;
        if (_animation) {
            _animation->step(.1);
            state = _animation->lerp();
            if (_animation->done()) {
                _animation.reset();
            }
        }

        drawRect(surface,
                 state.x,
                 state.y,
                 state.width,
                 state.height,
                 state.sdlColor());

        drawRect(surface, state.x, state.y, state.width, 1, state.borderColor);
        drawRect(surface,
                 state.x,
                 state.y + state.height - 1,
                 state.width,
                 1,
                 state.borderColor);
        drawRect(surface, state.x, state.y, 1, state.height, state.borderColor);
        drawRect(surface,
                 state.x + state.width - 1,
                 state.y,
                 1,
                 state.height,
                 state.borderColor);
    }

    auto &state() {
        return _state;
    }

    bool mouseDown(SDL_MouseButtonEvent &event) override {
        if (event.x > _state.x && event.x < _state.x + _state.width &&
            event.y > _state.y && event.y < _state.y + _state.height) {

            _onClick();

            return true;
        }

        return false;
    }
};

struct Layout : public View {
    bool _visible = true;

    std::vector<std::shared_ptr<View>> _children;

    template <typename T, typename Args>
    T &createChild(Args &&forward) {
        _children.push_back(std::make_shared<T>(std::forward(forward)));
        return static_cast<T &>(*_children.back());
    }

    template <typename T>
    T &createChild() {
        _children.push_back(std::make_shared<T>());
        return static_cast<T &>(*_children.back());
    }

    void draw(sdl::SurfaceView surface) override {
        if (!_visible) {
            return;
        }
        for (auto &child : _children) {
            child->draw(surface);
        }
    }

    bool mouseDown(SDL_MouseButtonEvent &event) override {
        for (auto &child : _children) {
            if (child->mouseDown(event)) {
                return true;
            }
        }

        return false;
    }
};

template <typename T>
auto animateIn(T &button, float delay = 0)
    -> std::shared_ptr<Animation<typename T::State>> {
    auto animation = std::make_shared<Animation<Button::State>>();
    animation->to = animation->from = button.state();
    animation->from.x = -100;
    ;
    animation->delay = delay;
    return animation;
}

template <typename T>
auto animateOut(T &button, float delay = 0)
    -> std::shared_ptr<Animation<typename T::State>> {
    auto animation = std::make_shared<Animation<Button::State>>();
    animation->from = button.state();
    animation->to = button.state();
    animation->to.x = -100;
    animation->delay = delay;
    return animation;
}

// Test function: Refactor
void setupGui(Layout &layout) {

    auto buttons = std::vector<Button *>{};

    for (size_t i = 0; i < 3; ++i) {
        auto &button = layout.createChild<Button>();
        button
            .state() //
            .position(100, 100 + i * 30)
            .size(100, 20);

        button.animation(animateIn(button, i * 1));

        buttons.push_back(&button);
    }

    for (auto button : buttons) {
        button->onClick([buttons]() {
            int i = 0;
            for (auto button : buttons) {
                button->animation(animateOut(*button, i * 1));
                ++i;
            }
        });
    }
}
