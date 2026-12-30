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

Debug::~Debug() {
    FILE *file = std::freopen(_outputPath.c_str(), "a+", stdout);
    if (NULL == file) {
        debug.error("File '%s' does not exist!", _outputPath.c_str());
        return;
    }
    std::fclose(file);
}

void Debug::Init() {
}
void Debug::Free() {
}

void Debug::SetLogLevel(Level level) { _currentLogLevel = level; }
void Debug::SetConsoleColor(Level level) const {
    std::cout << "\033[" << (int)_levelColorAnsiCodes[level] << ";0;0m";
}

#pragma region LOGGING

void Debug::log(Level level, const char *format, std::va_list args) const {
    if (level >= NONE)
        return;
    if (level < _currentLogLevel)
        return;

    SetConsoleColor(level);
    int result = std::vprintf(format, args);
    std::cout << std::endl;
    if (result < 0)
        log(ERROR, "[Debug::log] Wrong format '%s'", format);
    if (level == FATAL)
        exit(1);
}
void Debug::log(Level level, const char *format, ...) const {
    std::va_list args;
    va_start(args, format);
    log(level, format, args);
    va_end(args);
}
void Debug::info(const char *format, ...) const {
    std::va_list args;
    va_start(args, format);
    log(INFO, format, args);
    va_end(args);
}
void Debug::warning(const char *format, ...) const {
    std::va_list args;
    va_start(args, format);
    log(WARNING, format, args);
    va_end(args);
}
void Debug::error(const char *format, ...) const {
    std::va_list args;
    va_start(args, format);
    log(ERROR, format, args);
    va_end(args);
}
void Debug::fatal(const char *format, ...) const {
    std::va_list args;
    va_start(args, format);
    log(FATAL, format, args);
    va_end(args);
}
void Debug::PrintCodeLocation(Level level) const {
    log(level, "%s Line %d", __FILE__, __LINE__);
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

unsigned Debug::PopGlErrors(const char *headerFormat, ...) const {
    va_list argptr;
    va_start(argptr, headerFormat);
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
        std::string errorMsg(headerFormat);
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

#pragma region UTILITY
const char *TextFormat(const char *format, ...) {
    const size_t SIZE = 256;
    static char buffer[SIZE];
    std::memset(buffer, 0, SIZE);
    std::va_list args;
    va_start(args, format);
    std::vsnprintf(buffer, SIZE, format, args);
    va_end(args);
    return buffer;
}
#pragma endregion

#pragma region JSON
Json::Value Debug::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_outputPath)] = JsonUtility::ToJson(_outputPath);
    jsonObject[VAR_NAME(_currentLogLevel)] =
        JsonUtility::ToJson((int)_currentLogLevel);
    jsonObject[VAR_NAME(_levelColorAnsiCodes)] =
        JsonUtility::ToJson(_levelColorAnsiCodes);
    return jsonObject;
}
void Debug::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(_outputPath)], _outputPath);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_currentLogLevel)],
                          (int &)_currentLogLevel);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_levelColorAnsiCodes)],
                          _levelColorAnsiCodes);
}
JSON_FILE_IO_IMPL(Debug)

#pragma endregion

#pragma region EDITOR
#if DEBUG_MODE
void Debug::Edit() {
    IMGUI_UTILITY_EDIT_JSON("Json")
}
#endif
#pragma endregion

} // namespace Engine