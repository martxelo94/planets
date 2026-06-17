#include "window.hpp"
#include "engine/math/ray_3d.hpp"

namespace Engine {

Window window;

void WindowSizeCallback(GLFWwindow* handle, int xSize, int ySize)
{
	window._size = {xSize, ySize};
}
void WindowPosCallback(GLFWwindow* handle, int xoffset, int yoffset)
{
	window._position = {xoffset, yoffset};
}

void WindowFocusCallback(GLFWwindow *handle, int focus) {
  window._isFocus = focus == 1;
}

void Window::Initialize(const ivec2 &size, const char *title) {

  // set OpenGL context version
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
  glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);
  glfwWindowHint(GLFW_MAXIMIZED, GLFW_FALSE);

  _window = glfwCreateWindow(_size.x, _size.y, _name.c_str(), NULL, NULL);
  glfwGetWindowPos(_window, &_position.x, &_position.y);

  glfwSetWindowSizeCallback(_window, WindowSizeCallback);
  glfwSetWindowPosCallback(_window, WindowPosCallback);
  glfwSetWindowFocusCallback(_window, WindowFocusCallback);
}
void Window::Update() { glfwPollEvents(); }
void Window::Free() { glfwDestroyWindow(_window); }

void Window::SetFullScreen(bool isFullScreen) {
  if (isFullScreen == _isFullScreen)
    return;
  GLFWmonitor *monitor = glfwGetPrimaryMonitor();

  const GLFWvidmode *mode = glfwGetVideoMode(monitor);
  glfwSetWindowMonitor(_window, isFullScreen ? monitor : NULL, _position.x,
                       _position.y, _size.x, _size.y, mode->refreshRate);
  glViewport(0, 0, _size.x, _size.y);
  _isFullScreen = isFullScreen;
}

void Window::Resize(const ivec2 &size) {
  _size = {size.x, size.y};
  glfwSetWindowSize(_window, size.x, size.y);
  glViewport(0, 0, size.x, size.y);
}

mat3 Window::WindowToNdc() const {
  return mat3(2.f / _size.x, 0, 0, 0, -2.f / _size.y, 0, -1, 1, 1);
}

mat3 Window::NdcToWindow() const {
  return mat3((float)_size.x / 2.f, 0, 0, 0, (float)_size.y / 2.f, 0,
              (float)_size.x / 2.f, (float)_size.y / 2.f, 1);
}

bool Window::ShouldClose() const { return glfwWindowShouldClose(_window); }

Math::Ray3D Window::RayCast(const vec2 &screenPosition) const {
  vec3 position{screenPosition, 1.f};
  position = WindowToNdc() * position;
  position.z = -1.f;
  return Math::Ray3D{position, vec3{0, 0, 1}};
}
} // namespace Engine
