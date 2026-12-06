#include "managers/input_manager.hpp"

void InputManager::on_key(int key, int action) {
    if (key < 0 || key > GLFW_KEY_LAST) {
        return;
    }
    keys[key].update(action);
}

void InputManager::on_button(int button, int action) {
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) {
        return;
    }
    buttons[button].update(action);
}

void InputManager::on_cursor(double xpos, double ypos) {
    glm::dvec2 pos{xpos, ypos};

    if (cursor_initialized) {
        cursor_delta += pos - cursor_pos;
    }

    cursor_pos = pos;
    cursor_initialized = true;
}

void InputManager::on_scroll(double xoffset, double yoffset) {
    scroll_delta += glm::dvec2{xoffset, yoffset};
}

const ButtonState& InputManager::get_key(int key) {
    return keys.at(key);
}
const ButtonState& InputManager::get_mouse(int key) {
    return buttons.at(key);
}

const glm::dvec2& InputManager::get_cursor_pos() {
    return cursor_pos;
}

const glm::dvec2& InputManager::get_cursor_delta() {
    return cursor_delta;
}

const glm::dvec2& InputManager::get_scroll_delta() {
    return scroll_delta;
}

void InputManager::begin_frame() {
    for (auto& key : keys) {
        key.pressed = false;
        key.released = false;
    }
    for (auto& button : buttons) {
        button.pressed = false;
        button.released = false;
    }
    cursor_delta = {0.0, 0.0};
    scroll_delta = {0.0, 0.0};
}
