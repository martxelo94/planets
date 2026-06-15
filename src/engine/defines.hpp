#ifndef DEFINES_HPP
#define DEFINES_HPP

#define DEBUG_MODE !NDEBUG

#define VAR_NAME(var) #var

#define PRINT_SEPARATOR_STR "------------------------------------------------------"

#if __unix__
#define RESOURCES_PATH "resources/"
#else
#define RESOURCES_PATH "../../resources/"
#endif

#if DEBUG_MODE
#if __unix__
#define RESOURCES_TESTS_PATH "resources_tests/"
#else
#define RESOURCES_TESTS_PATH "../../resources_tests/"
#endif
#endif

#endif
