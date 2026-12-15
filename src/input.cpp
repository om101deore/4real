#include "input.hpp"

bool Input::is_down(int key) const {
    return valid(key) && _down[key];
}

bool Input::was_pressed(int key) const {
    return valid(key) && _pressed[key];
}

bool Input::was_released(int key) const {
    return valid(key) && _released[key];
}

float Input::axis(int negative_key, int positive_key) const {
    float value = 0.0f;
    if (is_down(negative_key)) value -= 1.0f;
    if (is_down(positive_key)) value += 1.0f;
    return value;
}

void Input::begin_frame() {
    _pressed.reset();
    _released.reset();
}

void Input::on_key(int key, int action) {
    if (!valid(key)) return;  // GLFW_KEY_UNKNOWN is -1

    if (action == GLFW_PRESS) {
        _down[key] = true;
        _pressed[key] = true;
    } else if (action == GLFW_RELEASE) {
        _down[key] = false;
        _released[key] = true;
    }
    // GLFW_REPEAT is ignored: is_down() already covers "held".
}
