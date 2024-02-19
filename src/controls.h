#pragma once

#include <array>

struct Controls {
    enum Key {
        Fire,
        Left,
        Right,
        Up,
        Down,

        Count,
    };

    struct State {
        int _state = 0;
        bool _isNewPressed = 0;
        bool _isNewReleased = 0;

        void setValue(bool value) {
            _isNewPressed = value && (_state != value);
            _isNewReleased = !value && (_state != value);
            _state = value;
        }

        bool isPressed() const {
            return _state;
        }

        bool isNewPress() {
            if (_isNewPressed) {
                _isNewPressed = false;
                return true;
            }
            return false;
        }

        bool isNewRelease() {
            if (_isNewReleased) {
                _isNewReleased = false;
                return true;
            }
            return false;
        }
    };

    std::array<State, Count> states;

    void setKey(Key key, bool value) {
        states.at(key).setValue(value);
    }

    auto &at(Key key) {
        return states.at(key);
    }
};
