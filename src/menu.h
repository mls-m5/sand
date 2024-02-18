#pragma once

#include "sdlpp/surface.hpp"
#include <SDL2/SDL_events.h>
#include <array>
#include <cmath>
#include <functional>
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
    T _from;
    T _to;

    T &from() {
        return _from;
    }

    T &to() {
        return _to;
    }

    T lerp() {
        auto res = T{};

        auto a = _from.get();
        auto b = _to.get();

        auto r = res.get();
        for (size_t i = 0; i < a.size(); ++i) {
            *r.at(i) = std::lerp<float>(*a.at(i), *b.at(i), t);
        }

        return res;
    }

    void step(float dt) {
        t += dt;

        if (t > 1) {
            t = 1;
        }
    }

    bool done() {
        return this->t > 1;
    }
};

struct Button : public View {
    struct State {
        float x = 0;
        float y = 0;
        float width = 100;
        float height = 100;

        float r = 0;
        float g = 0;
        float b = 0;
        float a = 255;

        sdl::Color color() const {
            return sdl::Color{static_cast<uint8_t>(r),
                              static_cast<uint8_t>(g),
                              static_cast<uint8_t>(b),
                              static_cast<uint8_t>(a)};
        }

        auto get() {
            return std::array{&x, &y, &width, &height, &r, &g, &b, &a};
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

        auto rect = sdl::Rect{
            static_cast<int>(state.x),
            static_cast<int>(state.y),
            static_cast<int>(state.width),
            static_cast<int>(state.height),
        };

        surface.fillRect(rect, state.color());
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
auto animateIn(T &button) -> std::shared_ptr<Animation<typename T::State>> {
    auto animation = std::make_shared<Animation<Button::State>>();
    animation->to() = animation->from() = button.state();
    animation->from().position(-100, -100);
    return animation;
}

template <typename T>
auto animateOut(T &button) -> std::shared_ptr<Animation<typename T::State>> {
    auto animation = std::make_shared<Animation<Button::State>>();
    animation->from() = button.state();
    animation->to() = button.state();
    animation->to().position(-100, -100);
    return animation;
}

// Test function: Refactor
void setupGui(Layout &layout) {
    auto &button = layout.createChild<Button>();
    button
        .state() //
        .position(100, 100)
        .size(100, 100);

    button.animation(animateIn(button));

    button.onClick([&]() { button.animation(animateOut(button)); });
}
