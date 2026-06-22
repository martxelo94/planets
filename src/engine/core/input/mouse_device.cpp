#include "mouse_device.hpp"
#include "engine/core/debug.hpp"
#include "engine/core/window.hpp"
#include "engine/math/ray_3d.hpp"

namespace Engine {
MouseDevice mouse;
void MouseButtonsCallback(GLFWwindow *windowHandle, int button, int action,
                          int mods) {}
// handle mouse position; top-left coordinate relative
void MouseMoveCallback(GLFWwindow *windowHandle, double xpos, double ypos) {}
// handle mouse enter/leave window area
void MouseWindowHoveredCallback(GLFWwindow *windowHandle, int entered) {}
// handle mouse scroll wheel
void MouseScrollCallback(GLFWwindow *windowHandle, double xoffset, double yoffset) {}

void MouseDevice::Init() {
  InputDevice::Init();
  glfwSetMouseButtonCallback(window.GetHandle(), MouseButtonsCallback);
  glfwSetCursorPosCallback(window.GetHandle(), MouseMoveCallback);
  glfwSetCursorEnterCallback(window.GetHandle(), MouseWindowHoveredCallback);
  glfwSetScrollCallback(window.GetHandle(), MouseScrollCallback);
  if (glfwRawMouseMotionSupported())
    glfwSetInputMode(window.GetHandle(), GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
  else
    debug.error("Current MACHINE does not support RAW_MOUSE_MOTION! Please, "
                   "consider upgrading your MACHINE.");
}

void MouseDevice::Free() {
  InputDevice::Free();
  glfwSetMouseButtonCallback(window.GetHandle(), NULL);
  glfwSetCursorPosCallback(window.GetHandle(), NULL);
  glfwSetCursorEnterCallback(window.GetHandle(), NULL);
  glfwSetScrollCallback(window.GetHandle(), NULL);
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