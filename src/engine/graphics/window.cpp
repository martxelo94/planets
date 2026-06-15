#include "window.hpp"

namespace Engine::Graphics {

void Window::Initialize(const ivec2 &size, const char *title) {}

void Window::Free() {}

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
  	_size = { size.x, size.y };
	glfwSetWindowSize(_window, size.x, size.y);
	glViewport(0, 0, size.x, size.y);

}

mat3 Window::WindowToNDC() const {
  return mat3(2.f / _size.x, 0, 0, 0, -2.f / _size.y, 0, -1, 1, 1);
}

mat3 Window::NDCToWindow() const {
  return mat3((float)_size.x / 2.f, 0, 0, 0, (float)_size.y / 2.f, 0,
              (float)_size.x / 2.f, (float)_size.y / 2.f, 1);
}

bool Window::ShouldClose() const {
  return glfwWindowShouldClose(_window);
}
} // namespace Engine::Graphics
