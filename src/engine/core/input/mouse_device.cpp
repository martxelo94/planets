#include "mouse_device.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/window.hpp"
#include "engine/math/ray_3d.hpp"

namespace Engine {
MouseDevice mouse;
void MouseButtonsCallback(GLFWwindow *windowHandle, int button, int action,
                          int mods) {
    // not used yet...
    (void)mods;

    assert(button >= GLFW_MOUSE_BUTTON_1);
    assert(button <= GLFW_MOUSE_BUTTON_LAST);
    mouse.set(button, (MouseDevice::KeyState)action);
}
// handle mouse position; top-left coordinate relative
void MouseMoveCallback(GLFWwindow *windowHandle, double xpos, double ypos) {
    mouse._position.x = xpos;
    mouse._position.y = window.GetHeight() - ypos;  // invert Y so it matches with OpenGL coordinate system
}
// handle mouse enter/leave window area
void MouseWindowHoveredCallback(GLFWwindow *windowHandle, int entered) {
    mouse._isOverWindow = entered;
}
// handle mouse scroll wheel
void MouseScrollCallback(GLFWwindow *windowHandle, double xoffset, double yoffset) {
    mouse._scrollOffset.x = xoffset;
    mouse._scrollOffset.y = yoffset;
}

void MouseDevice::Init() {
    InputDevice::Init();
    window.SetMouseButtonsCallback(MouseButtonsCallback);
    window.SetCursorPosCallback(MouseMoveCallback);
    window.SetCursorEnterCallback(MouseWindowHoveredCallback);
    window.SetScrollCallback(MouseScrollCallback);
    if (glfwRawMouseMotionSupported())
        window.SetInputMode(GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    else
        debug.error("Current MACHINE does not support RAW_MOUSE_MOTION! Please, "
                    "consider upgrading your MACHINE.");
}

void MouseDevice::Free() {
    InputDevice::Free();
    window.SetMouseButtonsCallback(NULL);
    window.SetCursorPosCallback(NULL);
    window.SetCursorEnterCallback(NULL);
    window.SetScrollCallback(NULL);
}

void MouseDevice::Update() {
    InputDevice::Update();
    _deltaPosition = _position - _prevPosition;
    _prevPosition = _position;
    _scroll = _scrollOffset - _prevScrollOffset;
    _prevScrollOffset = _scrollOffset;
}

Math::Ray3D MouseDevice::RayCast() const { return window.RayCast(_position); }
} // namespace Engine