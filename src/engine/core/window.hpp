#ifndef WINDOW_HPP
#define WINDOW_HPP

#include "engine/math/types.hpp"
#include "json_utility.hpp"

#include <GLFW/glfw3.h>
#include <string>

namespace Engine {
namespace Math {
struct Ray3D;
}

class Window {
    GLFWwindow *_window = nullptr;
    ivec2 _size = {800, 450};
    ivec2 _position = {0, 0};
    float _aspectRatio = 800.f / 450;
    bool _isFullScreen = false;
    bool _isFocus = false;
    std::string _name = "WINDOW NAME";

    // flags
    bool _isResizable = true;
    bool _isDecorated = true;
    bool _isMaximized = false;

    bool _saveChangesToFile = true;

public:
    Window() = default;
    ~Window();
    void Init();
    void Update();
    void Free();
    void SetFullScreen(bool isFullScreen);
    void Resize(const ivec2 &size);
    void SwapBuffers() const;
    // void MakeContextCurrent() const;
    void Screenshot(const char *path) const;
    mat3 WindowToNdc() const;
    mat3 NdcToWindow() const;
    mat4 Projection() const;
    bool ShouldClose() const;
    inline int GetWidth() const { return _size.x; }
    inline int GetHeight() const { return _size.y; }
    inline const ivec2 &GetSize() const { return _size; }
    inline float GetAspectRatio() const { return _aspectRatio; }
    // inline GLFWwindow *GetHandle() const { return _window; }
    inline bool IsFocus() const { return _isFocus; }
    Math::Ray3D RayCast(const vec2 &screenPosition) const;
    void SetVSync(bool value) const;

    friend void WindowSizeCallback(GLFWwindow *handle, int xSize, int ySize);
    friend void WindowPosCallback(GLFWwindow *handle, int xoffset, int yoffset);
    friend void WindowFocusCallback(GLFWwindow *handle, int focus);

    void SetKeyCallback(void (*callback)(GLFWwindow *, int, int, int, int)) const;
    void SetMouseButtonsCallback(void (*callback)(GLFWwindow *, int, int, int)) const;
    void SetCursorPosCallback(void (*callback)(GLFWwindow *, double, double)) const;
    void SetCursorEnterCallback(void (*callback)(GLFWwindow *, int)) const;
    void SetScrollCallback(void (*callback)(GLFWwindow *, double, double)) const;
    void SetInputMode(int mode, int value) const;
    JSON_PARSE_DECL(Window)
    JSON_FILE_IO_DECL(Window)
};
extern Window window;
} // namespace Engine

#endif