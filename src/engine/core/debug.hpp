#ifndef DEBUG_HPP
#define DEBUG_HPP

#include "engine/defines.hpp"
#include "json_utility.hpp"
#include <fstream>
#include <string>
#include <array>

#define CODE_LOCATION_TEXT_FORMAT "%s Line %i", __FILE__, __LINE__

namespace Engine {
class Debug {
public:
  enum Level { ALL = 0, INFO, WARNING, ERROR, FATAL, NONE };

private:
  std::string _outputPath;
  size_t _bufferSize = 256;
  Level _currentLogLevel = ALL;
  //https://www.geeksforgeeks.org/cpp/how-to-change-console-color-in-cpp/
  std::array<uint8_t, NONE> _levelColorAnsiCodes = {97, 97, 97, 97, 97};
  char *_buffer = nullptr;
  std::ofstream _outputFile;

  const std::string jsonPath = RESOURCES_PATH "json/singleton/debug.json";

public:
  Debug();
  ~Debug();

  // void Init();
  // void Free();
  private:
void log(Level level, const char *msg, va_list args);
public:
  void log(Level level, const char *msg, ...);
  void info(const char *msg, ...);
  void warning(const char *msg, ...);
  void error(const char *msg, ...);
  void fatal(const char *msg, ...);

  unsigned PopGlErrors(const char* msgHeader, ...);
  void SetLogLevel(Level level);
  inline Level GetLogLevel() const {return _currentLogLevel;}
private:
    void SetConsoleColor(Level level) const;

  JSON_FILE_IO_DECL(Log)
};
extern Debug debug;
void TextFormat(char* buffer, size_t bufferSize, const char* fmt, ...);
const char* TextFormat(const char* fmt, ...);
std::string GetApplicationDirectory();
} // namespace Engine

#endif