#include "window.hpp"
#include "debug.hpp"
#include "defines.hpp"
#include "graphics/postprocessing.hpp"

// // #include <GLFW/glfw3.h>
#include <fstream>
#include <glm/ext/matrix_clip_space.hpp>
#include <json/value.h>

#define JSON_PATH "json/singleton/window.json"

namespace Engine {

Window window;

#pragma region CALLBACKS
void FrameBufferSizeCallback(GLFWwindow *handle, int xSize, int ySize) {
    glViewport(0, 0, xSize, ySize);
    postprocessing.ResizeBuffers(xSize, ySize);

    debug.info("[FrameBufferSizeCallback]={%i,%i}", xSize, ySize);
}
void WindowSizeCallback(GLFWwindow *handle, int xSize, int ySize) {
    window._size = {xSize, ySize};
    window._aspectRatio = float(xSize) / ySize;

    // debug.info("[WindowSizeCallback]={%i,%i}", xSize, ySize);
}
void WindowPosCallback(GLFWwindow *handle, int xoffset, int yoffset) {
    window._position = {xoffset, yoffset};
    // debug.info("[WindowPosCallback]={%i,%i}", xoffset, yoffset);
}

void WindowFocusCallback(GLFWwindow *handle, int focus) {
    window._isFocus = focus == 1;
}
void WindowMonitorCallback(GLFWmonitor *monitor, int event) {
    debug.info("[Monitor Callback] Monitor name: %s", glfwGetMonitorName(monitor));
}
#pragma region CALLBACK SETTORS
void Window::SetKeyCallback(void (*callback)(GLFWwindow *, int, int, int, int)) const {
    glfwSetKeyCallback(_window, callback);
}

void Window::SetMouseButtonsCallback(void (*callback)(GLFWwindow *, int, int, int)) const {
    glfwSetMouseButtonCallback(_window, callback);
}
void Window::SetCursorPosCallback(void (*callback)(GLFWwindow *, double, double)) const {
    glfwSetCursorPosCallback(_window, callback);
}
void Window::SetCursorEnterCallback(void (*callback)(GLFWwindow *, int)) const {
    glfwSetCursorEnterCallback(_window, callback);
}
void Window::SetScrollCallback(void (*callback)(GLFWwindow *, double, double)) const {
    glfwSetScrollCallback(_window, callback);
}
void Window::SetInputMode(int mode, int value) const {
    glfwSetInputMode(_window, mode, value);
}
#pragma endregion

#pragma endregion

#pragma region WINDOW STATE

Window::~Window() {
    assert(_window == nullptr);
}
void Window::Init() {
    _aspectRatio = float(_size.x) / _size.y;

    // set OpenGL context version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, OPEN_GL_CONTEXT_VERSION_MAJOR);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, OPEN_GL_CONTEXT_VERSION_MINOR);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    glfwWindowHint(GLFW_RESIZABLE, _isResizable);
    glfwWindowHint(GLFW_DECORATED, _isDecorated);
    glfwWindowHint(GLFW_MAXIMIZED, _isMaximized);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, DEVELOP_MODE);

#if DEVELOP_MODE
    std::string windowTitle = _title;
#if DEBUG_MODE
    windowTitle += " - DEBUG";
#endif
#else
    const std::string &windowName = _title;
#endif
    _window = glfwCreateWindow(_size.x, _size.y, windowTitle.c_str(), NULL, NULL);
    if (_window == NULL)
        return;
    {
        // MONITORS
        // int monitorCount = 0;
        // GLFWmonitor **monitors = glfwGetMonitors(&monitorCount);
        // assert(monitorCount > 0);
        // _monitorIdx = std::min(_monitorIdx, monitorCount - 1);
        // glfwSetWindowMonitor(_window, monitors[_monitorIdx], _position.x, _position.y, _size.x, _size.y, GLFW_DONT_CARE);
    }

    glfwSetWindowPos(_window, _position.x, _position.y);
    glfwSetWindowSize(_window, _size.x, _size.y);
    // glfwGetWindowPos(_window, &_position.x, &_position.y);

    glfwMakeContextCurrent(_window);
    glfwSwapInterval(_isVsync);

    glfwSetWindowSizeCallback(_window, WindowSizeCallback);
    glfwSetWindowPosCallback(_window, WindowPosCallback);
    glfwSetWindowFocusCallback(_window, WindowFocusCallback);
    glfwSetFramebufferSizeCallback(_window, FrameBufferSizeCallback);
    glfwSetMonitorCallback(WindowMonitorCallback);
    {
        // GLAD SYSTEM
        int version = gladLoadGL(glfwGetProcAddress);
        debug.info("GL %d.%d\n", GLAD_VERSION_MAJOR(version), GLAD_VERSION_MINOR(version));
        if (!version) {
            debug.fatal("gladLoadGLLoader failed");
        }
    }
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void Window::Free() {
    glfwDestroyWindow(_window);
    _window = nullptr;
}

#pragma endregion

#pragma region METHODS
void Window::PollEvents() { glfwPollEvents(); }
void Window::SwapBuffers() const {
    glfwSwapBuffers(_window);
}
// void Window::MakeContextCurrent() const {
//     glfwMakeContextCurrent(_window);
// }

void Window::Screenshot(const char *path) const {
    std::ofstream outputFile(path, std::ios::trunc | std::ios::out);
    if (!outputFile.is_open()) {
        debug.error("[%s] path: '%s' - FAIL", __FUNCTION__, path);
        return;
    }
    std::string buffer(_size.x * _size.y * 3, 0);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, _size.x, _size.y, GL_BGR, GL_UNSIGNED_BYTE, buffer.data());

    uint8_t tga_header[18] = {0};
    // Data code type -- 2 - uncompressed RGB image.
    tga_header[2] = 2;
    // Image width - low byte
    tga_header[12] = _size.x & 0xFF;
    // Image width - high byte
    tga_header[13] = (_size.x >> 8) & 0xFF;
    // Image height - low byte
    tga_header[14] = _size.y & 0xFF;
    // Image height - high byte
    tga_header[15] = (_size.y >> 8) & 0xFF;
    // Color bit depth
    tga_header[16] = 24;

    outputFile << tga_header;
    outputFile << buffer;

    outputFile.close();
}

void Window::WindowHandleFunctionCall(void(fn)(GLFWwindow *)) const {
    fn(_window);
}
#pragma endregion

#pragma region SETTORS
void Window::SetTitle(const char *title) {
    _title = title;
    if(nullptr == _window){
        debug.warning("Window not initialized. Cannot change window title. Only changed internal variable.");
        return;
    }
    glfwSetWindowTitle(_window, title);
}
void Window::SetVsync(const bool value) {
    _isVsync = value;
    glfwSwapInterval(value);
}
void Window::SetFullScreen(const bool isFullScreen) {
    if (isFullScreen == _isFullScreen)
        return;
    assert(nullptr != _window);

    GLFWmonitor *monitor = glfwGetPrimaryMonitor();

    const GLFWvidmode *mode = glfwGetVideoMode(monitor);
    glfwSetWindowMonitor(_window, isFullScreen ? monitor : NULL, _position.x,
                         _position.y, _size.x, _size.y, mode->refreshRate);
    glViewport(0, 0, _size.x, _size.y);
    _isFullScreen = isFullScreen;
}

void Window::Resize(const ivec2 &size) {
    assert(nullptr != _window);

    _size = {size.x, size.y};
    _aspectRatio = float(_size.x) / _size.y;

    glfwSetWindowSize(_window, size.x, size.y);
    glViewport(0, 0, size.x, size.y);
}

#pragma endregion

#pragma region GETTORS

bool Window::ShouldClose() const { return glfwWindowShouldClose(_window); }
int Window::GetKey(int keyCode) const {
    return glfwGetKey(_window, keyCode);
}
const char *Window::GetTitle() const {
#if DEBUG_MODE
    const std::string glfwTitle = glfwGetWindowTitle(_window);
    assert(glfwTitle == _title);
#endif
    return _title.c_str();
}
#pragma endregion

#pragma region TRANSFORMS
vec2 Window::WindowToNdc(const vec2 &windowSize, const vec2 &windowPos) {
    return {
        (2.0f / windowSize.x) * windowPos.x - 1.0f,
        (2.0f / windowSize.y) * windowPos.y - 1.0f};
}
float Window::WindowToNdcAxis(float windowAxisLength, float windowLength) {
    return (2.0f / windowAxisLength) * windowLength - 1.0f;
}
mat3 Window::TransformWindowToNdc(const vec2 &windowSize) {
    // GLM is COLUMN MAYOR!
    return mat3(2.f / windowSize.x, 0, 0,
                0, 2.f / windowSize.y, 0,
                -1, -1, 1);
}
vec2 Window::NdcToWindow(const vec2 &windowSize, const vec2 &ndcPos) {
    const vec2 hw = windowSize * 0.5f;
    return {
        hw.x * ndcPos.x + hw.x,
        hw.y * ndcPos.y + hw.y};
}
mat3 Window::TransformNdcToWindow(const vec2 &windowSize) {
    const vec2 hw = windowSize * 0.5f;
    // GLM is COLUMN MAYOR!
    return mat3(hw.x, 0, 0,
                0, hw.y, 0,
                hw.x, hw.y, 0);
}
mat4 Window::Projection(const vec2 &windowSize, float near, float far) {
    return glm::ortho(0.0f, (float)windowSize.x, 0.0f, (float)windowSize.y, near, far);
}
#pragma endregion

#pragma region JSON
Json::Value Window::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_size)] = JsonUtility::ToJson(_size);
    jsonObject[VAR_NAME(_position)] = JsonUtility::ToJson(_position);
    jsonObject[VAR_NAME(_monitorIdx)] = JsonUtility::ToJson(_monitorIdx);
    jsonObject[VAR_NAME(_isFullScreen)] = JsonUtility::ToJson(_isFullScreen);
    jsonObject[VAR_NAME(_isVsync)] = JsonUtility::ToJson(_isVsync);
    jsonObject[VAR_NAME(_title)] = JsonUtility::ToJson(_title);
    jsonObject[VAR_NAME(_isResizable)] = JsonUtility::ToJson(_isResizable);
    jsonObject[VAR_NAME(_isDecorated)] = JsonUtility::ToJson(_isDecorated);
    jsonObject[VAR_NAME(_isMaximized)] = JsonUtility::ToJson(_isMaximized);
    jsonObject[VAR_NAME(_saveChangesToFile)] = JsonUtility::ToJson(_saveChangesToFile);
    return jsonObject;
}
void Window::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(_size)], _size);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_position)], _position);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_monitorIdx)], _monitorIdx);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_isFullScreen)], _isFullScreen);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_isVsync)], _isVsync);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_title)], _title);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_isResizable)], _isResizable);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_isDecorated)], _isDecorated);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_isMaximized)], _isMaximized);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_saveChangesToFile)], _saveChangesToFile);
}
bool Window::ToFile(const char *path) const {
    if (!_saveChangesToFile)
        return false;

    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool Window::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}
#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE
void Window::Edit() {
    IMGUI_UTILITY_EDIT_JSON("Json")
}
#endif
#pragma endregion
} // namespace Engine
