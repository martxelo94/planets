#include "debug.hpp"
#include "core/json_utility.hpp"
#include "defines.hpp"

// #include <GLFW/glfw3.h>
#include <cstdarg>
#include <cstdio>
#include <iostream>

#define JSON_PATH "json/singleton/debug.json"

namespace Engine {
Debug debug;

Debug::Debug() {
    size_t defaultBufferSize = _bufferSize;
    _buffer = new char[_bufferSize];
    FromFile(ResourcesPath(JSON_PATH).c_str());
    try {

        _outputFile.open(_outputPath,
                         std::ios::out | std::ios::trunc);
    } catch (std::ios_base::failure &e) {
        debug.fatal(e.what());
    }
    // assert(_outputFile.is_open());
    if (_bufferSize != defaultBufferSize) {
        delete[] _buffer;
        _buffer = new char[_bufferSize];
    }
}

Debug::~Debug() {
    ToFile(ResourcesPath(JSON_PATH).c_str());
    _outputFile.close();
    delete[] _buffer;
    _buffer = nullptr;
}

// void Debug::Init(){
// FromFile(ResourcesPath(JSON_PATH).c_str());
// _buffer = new char[_bufferSize];
// _outputFile.open(_outputPath,
//                  std::ios::trunc | std::ios::out | std::ios::app);
// }
// void Debug::Free(){
// _outputFile.close();
// delete[] _buffer;
// _buffer = nullptr;
// ToFile(ResourcesPath(JSON_PATH).c_str());
// }

EDITOR_GUI_IMPL(Debug, {EDITOR_GUI_COLLAPSING_HEADER(Debug)
                            EDITOR_GUI_JSON})

void Debug::SetLogLevel(Level level) { _currentLogLevel = level; }
void Debug::SetConsoleColor(Level level) const {
    std::cout << "\033[" << (int)_levelColorAnsiCodes[level] << ";0;0m";
}

#pragma region LOGGING

void Debug::log(Level level, const char *msg, va_list args) {
    if (level >= NONE)
        return;
    if (level < _currentLogLevel)
        return;

    vsnprintf(_buffer, _bufferSize, msg, args);
    SetConsoleColor(level);
    std::cout << _buffer << std::endl;
    _outputFile << _buffer << std::endl;

    if (level == FATAL)
        exit(1);
}
void Debug::log(Level level, const char *msg, ...) {
    va_list args;
    va_start(args, msg);
    log(level, msg, args);
    va_end(args);
}
void Debug::info(const char *msg, ...) {
    va_list args;
    va_start(args, msg);
    log(INFO, msg, args);
    va_end(args);
}
void Debug::warning(const char *msg, ...) {
    va_list args;
    va_start(args, msg);
    log(WARNING, msg, args);
    va_end(args);
}
void Debug::error(const char *msg, ...) {
    va_list args;
    va_start(args, msg);
    log(ERROR, msg, args);
    va_end(args);
}
void Debug::fatal(const char *msg, ...) {
    va_list args;
    va_start(args, msg);
    log(FATAL, msg, args);
    va_end(args);
}

#pragma endregion

#pragma region OPEN_GL ERROR LOGGING

namespace {
const char *GlErrorName(GLenum errorCode) {
    switch (errorCode) {
    case GL_INVALID_ENUM:
        return "INVALID_ENUM";
    case GL_INVALID_VALUE:
        return "INVALID_VALUE";
    case GL_INVALID_OPERATION:
        return "INVALID_OPERATION";
    case GL_STACK_OVERFLOW:
        return "STACK_OVERFLOW";
    case GL_STACK_UNDERFLOW:
        return "STACK_UNDERFLOW";
    case GL_OUT_OF_MEMORY:
        return "OUT_OF_MEMORY";
    case GL_INVALID_FRAMEBUFFER_OPERATION:
        return "INVALID_FRAMEBUFFER_OPERATION";
    }
    return NULL;
}
const char *GlDebugSourceName(GLenum source) {
    switch (source) {
    case GL_DEBUG_SOURCE_API:
        return "API";
    case GL_DEBUG_SOURCE_WINDOW_SYSTEM:
        return "Window System";
    case GL_DEBUG_SOURCE_SHADER_COMPILER:
        return "Shader Compiler";
    case GL_DEBUG_SOURCE_THIRD_PARTY:
        return "Third Party";
    case GL_DEBUG_SOURCE_APPLICATION:
        return "Application";
    case GL_DEBUG_SOURCE_OTHER:
        return "Other";
    }
    return NULL;
}
const char *GlDebugTypeName(GLenum type) {
    switch (type) {
    case GL_DEBUG_TYPE_ERROR:
        return "Error";
    case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR:
        return "Deprecated Behaviour";
    case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:
        return "Undefined Behaviour";
    case GL_DEBUG_TYPE_PORTABILITY:
        return "Portability";
    case GL_DEBUG_TYPE_PERFORMANCE:
        return "Performance";
    case GL_DEBUG_TYPE_MARKER:
        return "Marker";
    case GL_DEBUG_TYPE_PUSH_GROUP:
        return "Push Group";
    case GL_DEBUG_TYPE_POP_GROUP:
        return "Pop Group";
    case GL_DEBUG_TYPE_OTHER:
        return "Other";
    }
    return NULL;
}
const char *GlDebugSeverityName(GLenum severity) {
    switch (severity) {
    case GL_DEBUG_SEVERITY_HIGH:
        return "high";
    case GL_DEBUG_SEVERITY_MEDIUM:
        return "medium";
    case GL_DEBUG_SEVERITY_LOW:
        return "low";
    case GL_DEBUG_SEVERITY_NOTIFICATION:
        return "notification";
    }
    return NULL;
}
void APIENTRY glDebugOutput(GLenum source,
                            GLenum type,
                            unsigned int id,
                            GLenum severity,
                            GLsizei length,
                            const char *message,
                            const void *userParam) {
    if (id == 131169 || id == 131185 || id == 131218 || id == 131204)
        return; // ignore these non-significant error codes

    std::cout << "---------------" << std::endl;
    std::cout << "Debug message (" << id << "): " << message << std::endl;
    std::cout << "Source: " << GlDebugSourceName(source) << std::endl;
    std::cout << "Type: " << GlDebugTypeName(type) << std::endl;
    std::cout << "Severity: " << GlDebugSeverityName(severity) << std::endl;
}
} // namespace

unsigned Debug::PopGlErrors(const char *msgHeader, ...) {
    va_list argptr;
    va_start(argptr, msgHeader);
    unsigned errorCount = 0;
    std::ostringstream errorCodes;
    GLenum errorCode;
    while ((errorCode = glGetError()) != GL_NO_ERROR) {
        errorCount++;
        const char *errorName = GlErrorName(errorCode);
        errorCodes << std::showbase << std::hex << errorCode << ":"
                   << errorName << std::endl;
    }
    if (errorCount > 0) {
        std::string errorMsg(msgHeader);
        errorMsg.append("\n");
        errorMsg.append(errorCodes.str());
        log(Debug::ERROR, errorMsg.c_str(), argptr);
    }
    va_end(argptr);
    return errorCount;
}

void Debug::SetGlDebugCallback() {
    int flags;
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (!(flags & GL_CONTEXT_FLAG_DEBUG_BIT))
        return;
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(glDebugOutput, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
}
#pragma endregion

#pragma region JSON
Json::Value Debug::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_outputPath)] = JsonUtility::ToJson(_outputPath);
    jsonObject[VAR_NAME(_bufferSize)] = JsonUtility::ToJson(_bufferSize);
    jsonObject[VAR_NAME(_currentLogLevel)] =
        JsonUtility::ToJson((int)_currentLogLevel);
    jsonObject[VAR_NAME(_levelColorAnsiCodes)] =
        JsonUtility::ToJson(_levelColorAnsiCodes);
    return jsonObject;
}
void Debug::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(_outputPath)], _outputPath);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_bufferSize)], _bufferSize);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_currentLogLevel)],
                          (int &)_currentLogLevel);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_levelColorAnsiCodes)],
                          _levelColorAnsiCodes);
}
bool Debug::ToFile(const char *path) const {
    Json::Value jsonObject = ToJson();
    return JsonUtility::ToFile(path, jsonObject);
}
bool Debug::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    FromJson(jsonObject);
    return true;
}
#pragma endregion

#pragma region UTILITY
const char *TextFormat(const char *fmt, ...) {
    const size_t SIZE = 256;
    static char buffer[SIZE];
    memset(buffer, 0, SIZE);
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, SIZE, fmt, args);
    va_end(args);
    return buffer;
}

#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#define GetCurrentDir _getcwd
#endif
// https://stackoverflow.com/questions/143174/how-do-i-get-the-directory-that-a-program-is-running-from
std::string GetApplicationDirectory() {
#if _WIN32
    std::array<TCHAR, FILENAME_MAX> result;
    DWORD count = GetModuleFileName(NULL, result.data(), FILENAME_MAX);
    return std::string(result.begin(), result.end());
#else
    char result[FILENAME_MAX];
    ssize_t count = readlink("/proc/self/exe", result, FILENAME_MAX);
    return std::string(result, (count > 0) ? count : 0);
#endif
}
std::string ResourcesPath() {
    return
#if DEVELOP_MODE
        std::string(PROJECT_DIR)
#else
        GetApplicationDirectory()
#endif
        + "/resources/";
}
std::string ResourcesPath(const char *relativePath) {
    return ResourcesPath() + relativePath;
}
std::string ResourcesPath(const std::string &relativePath) {
    return ResourcesPath() + relativePath;
}
std::string TestResourcesPath() {
    return
#if DEVELOP_MODE
        std::string(PROJECT_DIR)
#else
        GetApplicationDirectory()
#endif
        + "/resources_test/";
}
std::string TestResourcesPath(const char *relativePath) {
    return TestResourcesPath() + relativePath;
}
std::string TestResourcesPath(const std::string &relativePath) {
    return TestResourcesPath() + relativePath;
}
#pragma endregion
} // namespace Engine