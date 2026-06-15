#ifndef LOG_HPP
#define LOG_HPP

namespace Engine{
    enum {LOG_ALL = 0, LOG_INFO, LOG_WARNING, LOG_ERROR, LOG_FATAL, LOG_NONE};
    void Log(int type, const char* msg, ...);
}

#endif