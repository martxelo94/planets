#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#define DEBUG_MODE 1

#define VAR_NAME(var) #var

#define PRINT_SEPARATOR_STR "------------------------------------------------------"

#if __unix__
#define RESOURCES_PATH "resources/"
#else
#define RESOURCES_PATH "../../resources/"
#endif

#endif
