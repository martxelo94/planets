#ifndef DEBUG_HPP
#define DEBUG_HPP

#include "core/layer.hpp"
#include "json_utility.hpp"
#include <fstream>
#include <string>
#include <array>

#define CODE_LOCATION_TEXT_FORMAT "%s Line %d", __FILE__, __LINE__
// #if DEBUG_MODE
// #else
// #define CODE_LOCATION_TEXT_FORMAT ""
// #endif

namespace Engine {
class Debug {
public:
    enum Level { ALL = 0,
                 INFO,
                 WARNING,
                 ERROR,
                 FATAL,
                 NONE };

private:
    std::string _outputPath;
    size_t _bufferSize = 256;
    Level _currentLogLevel = ALL;
    // https://www.geeksforgeeks.org/cpp/how-to-change-console-color-in-cpp/
    std::array<uint8_t, NONE> _levelColorAnsiCodes = {97, 97, 97, 97, 97};
    char *_buffer = nullptr;
    std::ofstream _outputFile;

public:
    Debug();
    ~Debug();

    // void Init();
    // void Free();
    EDITOR_GUI_DECL
    void SetLogLevel(Level level);
    inline Level GetLogLevel() const { return _currentLogLevel; }

private:
    void SetConsoleColor(Level level) const;
    void log(Level level, const char *msg, va_list args);

public:
    void log(Level level, const char *msg, ...);
    void info(const char *msg, ...);
    void warning(const char *msg, ...);
    void error(const char *msg, ...);
    void fatal(const char *msg, ...);

    unsigned PopGlErrors(const char *msgHeader, ...);
    static void SetGlDebugCallback();

private:
    JSON_PARSE_DECL
    JSON_FILE_IO_DECL
};
extern Debug debug;
const char *TextFormat(const char *fmt, ...);
std::string GetApplicationDirectory();
std::string ResourcesPath();
std::string ResourcesPath(const char *relativePath);
std::string ResourcesPath(const std::string &relativePath);
std::string TestResourcesPath();
std::string TestResourcesPath(const char *relativePath);
std::string TestResourcesPath(const std::string &relativePath);
} // namespace Engine

#endif