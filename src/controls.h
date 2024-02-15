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
        bool _isNew = 0;

        void setValue(bool value) {
            _isNew = value && (_state != value);
            _state = value;
        }

        bool isPressed() const {
            return _state;
        }

        bool isNewPress() {
            if (_isNew) {
                _isNew = false;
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
