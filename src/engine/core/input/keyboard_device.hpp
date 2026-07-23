#ifndef KEYBOARD_DEVICE_HPP
#define KEYBOARD_DEVICE_HPP

#include "input_device.hpp"
// #include <GLFW/glfw3.h>

#define KEYS_LOW_BOUND GLFW_KEY_SPACE
#define KEYS_HIGH_BOUND GLFW_KEY_LAST
#define KEY(ascii_code) ascii_code - KEYS_LOW_BOUND

namespace Engine {
class KeyboardDevice : public InputDevice<KEYS_LOW_BOUND, KEYS_HIGH_BOUND> {
    int _modFlag = 0;
public:
    void Init();
    void Free();

    bool Mod(int modFlag)const;

    friend void KeyboardCallback(GLFWwindow* windowHandle, int key, int scancode, int action, int mods);
};
extern KeyboardDevice keyboard;
} // namespace Engine

#endif