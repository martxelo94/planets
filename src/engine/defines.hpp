#ifndef ENGINE_DEFINES_HPP
#define ENGINE_DEFINES_HPP

#define DEVELOP_MODE 1

#define DEBUG_MODE !NDEBUG
#define HOT_RELOAD DEBUG_MODE && 1

#define VAR_NAME(var) #var

#define PRINT_SEPARATOR_STR "------------------------------------------------------"

// #if __unix__
// #define RESOURCES_PATH BINARY_DIR "/resources/"
// #else
// #define RESOURCES_PATH "../../resources/"
// #endif
// #if DEBUG_MODE
// #if __unix__
// #define RESOURCES_TESTS_PATH BINARY_DIR "resources_tests/"
// #else
// #define RESOURCES_TESTS_PATH "../../resources_tests/"
// #endif
// #endif

#define OPEN_GL_CONTEXT_VERSION_MAJOR 3
#define OPEN_GL_CONTEXT_VERSION_MINOR 3

#define JSON_IGNORE_UNSIGNED_TYPES 1

#endif
