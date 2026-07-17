#include "keyboard_device.hpp"
#include "engine/core/window.hpp"
#include <GLFW/glfw3.h>

#define DEBUG_INPUT 0
#if DEBUG_INPUT
#include "engine/core/debug.hpp"
#endif

namespace Engine {

KeyboardDevice keyboard;

void KeyboardCallback(GLFWwindow *windowHandle, int key, int scancode, int action, int mods) {

    // no support for repeated inputs (intended for text input)
    if (action == GLFW_REPEAT)
        return;
    // not used yet...
    (void)scancode;
#if DEBUG_INPUT
    debug.info("[KeyboardCallback] key: %s;action: %i; mods: %#08x", glfwGetKeyName(key, scancode), action, mods);
#endif
    assert(key >= KEYS_LOW_BOUND);
    assert(key <= KEYS_HIGH_BOUND);

    keyboard._modFlag = mods;
    // close window
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(windowHandle, GLFW_TRUE);

    keyboard.set(key, (KeyboardDevice::KeyState)action);
}

void KeyboardDevice::Init() {
    InputDevice::Init();
    window.SetKeyCallback(KeyboardCallback);
    window.SetInputMode(GLFW_STICKY_KEYS, GLFW_TRUE);
}

void KeyboardDevice::Free() {
    InputDevice::Free();
    window.SetKeyCallback(NULL);
}
bool KeyboardDevice::Mod(int modFlag) const {
    int result = modFlag & _modFlag;
    // debug.info("%i",result);
    return result == modFlag;
}
} // namespace Engine