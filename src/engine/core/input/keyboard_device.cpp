#include "keyboard_device.hpp"
#include "engine/core/window.hpp"

namespace Engine {

KeyboardDevice keyboard;

void KeyboardCallback(GLFWwindow *windowHandle, int key, int scancode, int action, int mods) {
    // not used yet...
    (void)scancode;
    (void)mods;

    assert(key >= KEYS_LOW_BOUND);
    assert(key <= KEYS_HIGH_BOUND);

    // close window
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(windowHandle, GLFW_TRUE);

    if (action == GLFW_PRESS) {
        keyboard.set(key, KeyboardDevice::KeyState::triggered);
    } else if (action == GLFW_RELEASE) {
        keyboard.set(key, KeyboardDevice::KeyState::up);
    }
}

void KeyboardDevice::Init() {
    InputDevice::Init();
    glfwSetKeyCallback(window.GetHandle(), KeyboardCallback);
}

void KeyboardDevice::Free() {
    InputDevice::Free();
    glfwSetKeyCallback(window.GetHandle(), NULL);
}
} // namespace Engine