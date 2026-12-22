#ifndef WINDOW_HPP
#define WINDOW_HPP

#include "math/types.hpp"
#include "json_utility.hpp"

#include <string>

namespace Engine {

class Window {
    GLFWwindow *_window = nullptr;
    // settings
    ivec2 _size = {800, 450};
    ivec2 _position = {0, 0};
    float _aspectRatio = 800.f / 450;
    int _monitorIdx = 0;

    std::string _title;

    bool _isFocus = false;
    bool _isFullScreen = false;
    bool _isVsync = false;

    // flags
    bool _isResizable = true;
    bool _isDecorated = true;
    bool _isMaximized = false;

    bool _saveChangesToFile = true;

public:
    Window() = default;
    ~Window();

    void Init();
    void Free();

#pragma region METHODS
public:
    static void PollEvents();
    void SwapBuffers() const;
    // void MakeContextCurrent() const;
    void Screenshot(const char *path) const;
    // Calls a function passing the GLFWwindow pointer as parameter
    void WindowHandleFunctionCall(void(fn)(GLFWwindow *)) const;
#pragma endregion

    void SetTitle(const char *title);
    void SetVsync(const bool value);
    void SetFullScreen(const bool isFullScreen);
    void Resize(const ivec2 &size);
#pragma region SETTORS

#pragma endregion

#pragma region GETTORS

    bool ShouldClose() const;
    int GetKey(int keyCode) const;
    const char *GetTitle() const;

    inline int GetWidth() const { return _size.x; }
    inline int GetHeight() const { return _size.y; }
    inline const ivec2 &GetSize() const { return _size; }
    inline float GetAspectRatio() const { return _aspectRatio; }
    inline bool IsFocus() const { return _isFocus; }

#pragma endregion

#pragma region TRANSFORMS
    static vec2 WindowToNdc(const vec2 &windowSize, const vec2 &windowPos);
    inline vec2 WindowToNdc(const vec2 &windowPos) { return WindowToNdc(_size, windowPos); }
    static float WindowToNdcAxis(float windowAxisLength, float windowLength);
    inline float WindowToNdcHorizontal(float windowLength) { return WindowToNdcAxis(_size.x, windowLength); }
    inline float WindowToNdcVertical(float windowLength) { return WindowToNdcAxis(_size.y, windowLength); }
    static mat3 TransformWindowToNdc(const vec2 &windowSize);
    inline mat3 TransformWindowToNdc() const { return TransformWindowToNdc(_size); }
    static vec2 NdcToWindow(const vec2 &windowSize, const vec2 &ndcPos);
    inline vec2 NdcToWindow(const vec2 &ndcPos) { return NdcToWindow(_size, ndcPos); }
    static mat3 TransformNdcToWindow(const vec2 &windowSize);
    inline mat3 TransformNdcToWindow() const { return TransformNdcToWindow(_size); }
    static mat4 Projection(const vec2 &windowSize, float near = -1.0f, float far = 1.0f);
    inline mat4 Projection(float near = -1.0f, float far = 1.0f) const { return Projection(_size, near, far); }
#pragma endregion

#pragma region CALLBACKS
    friend void WindowSizeCallback(GLFWwindow *handle, int xSize, int ySize);
    friend void WindowPosCallback(GLFWwindow *handle, int xoffset, int yoffset);
    friend void WindowFocusCallback(GLFWwindow *handle, int focus);
    friend void WindowMonitorCallback(GLFWmonitor *monitor, int event);

    void SetKeyCallback(void (*callback)(GLFWwindow *, int, int, int, int)) const;
    void SetMouseButtonsCallback(void (*callback)(GLFWwindow *, int, int, int)) const;
    void SetCursorPosCallback(void (*callback)(GLFWwindow *, double, double)) const;
    void SetCursorEnterCallback(void (*callback)(GLFWwindow *, int)) const;
    void SetScrollCallback(void (*callback)(GLFWwindow *, double, double)) const;
    void SetInputMode(int mode, int value) const;
#pragma endregion

#pragma region JSON
private:
    JSON_PARSE_DECL
public:
    JSON_FILE_IO_DECL
#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE
public:
    IMGUI_UTILITY_EDIT_DECL;
#endif
#pragma endregion
};
extern Window window;
} // namespace Engine

#endif