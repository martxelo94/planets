set(CMAKE_MIN_VERSION 3.16)
cmake_minimum_required(VERSION ${CMAKE_MIN_VERSION})
if(CMAKE_VERSION VERSION_LESS ${CMAKE_MIN_VERSION})
     message("Please consider to switch to CMake ${CMAKE_MIN_VERSION}")
endif()

set(PRJ_NAME planetas)
project(${PRJ_NAME}
    VERSION 0.0.1
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

enable_testing()

add_subdirectory(src/bindings)
add_subdirectory(src/engine)
add_subdirectory(src/game)
add_subdirectory(src/unit_test)
add_subdirectory(src/demo)

add_definitions(-DBINARY_DIR="${CMAKE_CURRENT_BINARY_DIR}")
add_definitions(-DPROJECT_DIR="${PROJECT_SOURCE_DIR}")
 