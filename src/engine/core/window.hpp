#ifndef WINDOW_HPP
#define WINDOW_HPP

#include "engine/math/types.hpp"
#include <GLFW/glfw3.h>
#include <string>

namespace Engine {
namespace Math {
struct Ray3D;
}

class Window {
  GLFWwindow *_window = nullptr;
  ivec2 _size;
  ivec2 _position;
  bool _isFullScreen = false;
  bool _isFocus = false;
  std::string _name;

public:
  void Initialize(const ivec2 &size, const char *title);
  void Update();
  void Free();
  void SetFullScreen(bool isFullScreen);
  void Resize(const ivec2 &size);
  mat3 WindowToNdc() const;
  mat3 NdcToWindow() const;
  bool ShouldClose() const;
  inline GLFWwindow *GetHandle() const { return _window; }
  inline bool IsFocus() const { return _isFocus; }
  Math::Ray3D RayCast(const vec2 &screenPosition) const;

  friend void WindowSizeCallback(GLFWwindow *handle, int xSize, int ySize);
  friend void WindowPosCallback(GLFWwindow *handle, int xoffset, int yoffset);
  friend void WindowFocusCallback(GLFWwindow *handle, int focus);
};
extern Window window;
} // namespace Engine

#endif