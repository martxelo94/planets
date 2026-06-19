#include "keyboard_device.hpp"
#include "engine/core/window.hpp"

namespace Engine {

KeyboardDevice keyboard;

void KeyboardCallback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    // not used yet...
    (void)scancode;
    (void)mods;

    assert(key >= KEYS_LOW_BOUND);
    assert(key <= KEYS_HIGH_BOUND);

    // close window
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);

    if (action == GLFW_PRESS) {
        keyboard.set(key, KeyboardDevice::KeyState::triggered);
    } else if (action == GLFW_RELEASE) {
        keyboard.set(key, KeyboardDevice::KeyState::up);
    }
}

void KeyboardDevice::Initialize() {
    InputDevice::Initialize();
    glfwSetKeyCallback(window.GetHandle(), KeyboardCallback);
}

void KeyboardDevice::Free() {
    InputDevice::Free();
    glfwSetKeyCallback(window.GetHandle(), NULL);
}
} // namespace Engine