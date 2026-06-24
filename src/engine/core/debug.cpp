#include "debug.hpp"
#include <GLFW/glfw3.h>
#include <cstdarg>
#include <cstdio>
#include <iostream>

namespace Engine {
Debug debug;

Debug::Debug() {
    size_t defaultBufferSize = _bufferSize;
    _buffer = new char[_bufferSize];
    FromFile(jsonPath.c_str());
    _outputFile.open(_outputPath,
                     std::ios::out | std::ios::app);
    assert(_outputFile.is_open());
    if (_bufferSize != defaultBufferSize) {
        delete[] _buffer;
        _buffer = new char[_bufferSize];
    }
}

Debug::~Debug() {
    ToFile(jsonPath.c_str());
    _outputFile.close();
    delete[] _buffer;
    _buffer = nullptr;
}

// void Debug::Init(){
// FromFile(jsonPath.c_str());
// _buffer = new char[_bufferSize];
// _outputFile.open(_outputPath,
//                  std::ios::trunc | std::ios::out | std::ios::app);
// }
// void Debug::Free(){
// _outputFile.close();
// delete[] _buffer;
// _buffer = nullptr;
// ToFile(jsonPath.c_str());
// }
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

unsigned Debug::PopGlErrors(const char *msgHeader, ...) {
    va_list argptr;
    va_start(argptr, msgHeader);
    unsigned errorCount = 0;
    std::ostringstream errorCodes;
    while (GLuint error = glGetError()) {
        errorCount++;
        errorCodes << std::showbase << std::hex << error << ":"
                   << glGetString(error) << std::endl;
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
void Debug::SetLogLevel(Level level) { _currentLogLevel = level; }
void Debug::SetConsoleColor(Level level) const {
    std::cout << "\033[" << (int)_levelColorAnsiCodes[level] << ";0;0m";
}
bool Debug::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_outputPath)] = JsonUtility::ToJson(_outputPath);
    jsonObject[VAR_NAME(_bufferSize)] = JsonUtility::ToJson(_bufferSize);
    jsonObject[VAR_NAME(_currentLogLevel)] =
        JsonUtility::ToJson((int)_currentLogLevel);
    jsonObject[VAR_NAME(_levelColorAnsiCodes)] =
        JsonUtility::ToJson(_levelColorAnsiCodes);
    return JsonUtility::ToFile(path, jsonObject);
}
bool Debug::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(_outputPath)], _outputPath);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_bufferSize)], _bufferSize);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_currentLogLevel)],
                          (int &)_currentLogLevel);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_levelColorAnsiCodes)],
                          _levelColorAnsiCodes);
    return true;
}
void TextFormat(char *buffer, size_t bufferSize, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    snprintf(buffer, bufferSize, fmt, args);
    va_end(args);
}
const char *TextFormat(const char *fmt, ...) {
    const size_t SIZE = 256;
    static char buffer[SIZE];
    memset(buffer, 0, SIZE);
    va_list args;
    va_start(args, fmt);
    TextFormat(buffer, SIZE, fmt, args);
    va_end(args);
    return buffer;
}

#include <stdio.h>
#ifdef WINDOWS
#include <windows.h>
#else
#include <unistd.h>
#define GetCurrentDir _getcwd
#endif
// https://stackoverflow.com/questions/143174/how-do-i-get-the-directory-that-a-program-is-running-from
std::string GetApplicationDirectory() {
    char result[FILENAME_MAX];
#if WINDOWS
    return std::string(result, GetModuleFileName(NULL, result, FILENAME_MAX));
#else
    ssize_t count = readlink("/proc/self/exe", result, FILENAME_MAX);
    return std::string(result, (count > 0) ? count : 0);
#endif
}
} // namespace Engine