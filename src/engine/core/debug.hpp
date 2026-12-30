#ifndef DEBUG_HPP
#define DEBUG_HPP

#include "json_utility.hpp"
#include "defines.hpp"
#include <string>
#include <array>
#include <cstdarg>

#define CODE_LOCATION_TEXT_FORMAT "%s Line %d", __FILE__, __LINE__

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
    Level _currentLogLevel = ALL;
    // https://www.geeksforgeeks.org/cpp/how-to-change-console-color-in-cpp/
    std::array<uint8_t, NONE> _levelColorAnsiCodes = {97, 97, 97, 97, 97};
    std::string _outputPath = "log.txt";

public:
    Debug() = default;
    ~Debug();
    void Init();
    void Free();
    void SetLogLevel(Level level);
    inline Level GetLogLevel() const { return _currentLogLevel; }

private:
    void SetConsoleColor(Level level) const;
    void log(Level level, const char *format, std::va_list args) const;

public:
    void log(Level level, const char *format, ...) const;
    void info(const char *format, ...) const;
    void warning(const char *format, ...) const;
    void error(const char *format, ...) const;
    void fatal(const char *format, ...) const;

    void PrintCodeLocation(Level level) const;
    unsigned PopGlErrors(const char *headerFormat, ...) const;
    static void SetGlDebugCallback();

private:
    JSON_PARSE_DECL
public:
    JSON_FILE_IO_DECL

#if DEBUG_MODE
public:
    IMGUI_UTILITY_EDIT_DECL;
#endif
};

extern Debug debug;

const char *TextFormat(const char *fmt, ...);
} // namespace Engine

#endif