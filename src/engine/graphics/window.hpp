#ifndef WINDOW_HPP
#define WINDOW_HPP

#include "engine/math/types.hpp"
#include <GLFW/glfw3.h>
// #include <glad/gl.h>
namespace Engine::Graphics {

class Window {
  GLFWwindow *_window = nullptr;
  ivec2 _size;
  ivec2 _position;
  bool _isFullScreen = false;

public:
  void Initialize(const ivec2 &size, const char *title);
  void Free();
  void SetFullScreen(bool isFullScreen);
  void Resize(const ivec2 &size);
  mat3 WindowToNDC() const;
  mat3 NDCToWindow() const;
  bool ShouldClose() const;
};
} // namespace Engine::Graphics

#endif