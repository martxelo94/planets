cmake_minimum_required(VERSION 3.15)
set(PRJ_NAME planetas)
project(${PRJ_NAME})

set(CMAKE_CXX_STANDARD 17)

# include(CMakeDependentOption)
# cmake_dependent_option(GLFW_BUILD_WAYLAND "Build support for Wayland" ON "UNIX;NOT APPLE" OFF)

# find_package(raylib REQUIRED)
find_package(jsoncpp REQUIRED)
find_package(CppUTest REQUIRED)
find_package(glm REQUIRED)
find_package(glad REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Freetype REQUIRED)
find_package(PNG REQUIRED)
find_package(JPEG REQUIRED)
find_package(libnoise REQUIRED)
find_package(imgui REQUIRED)
find_package(imguizmo REQUIRED)

include_directories("CUnit" "src")

file(GLOB_RECURSE SOURCES_C "src/*.c" "bindings/*.c")
file(GLOB_RECURSE SOURCES_CPP "src/*.cpp" "bindings/*.cpp")

set(SOURCES)
list(APPEND SOURCES ${SOURCES_CPP})
list(APPEND SOURCES ${SOURCES_C})

# message(NOTICE ${SOURCES_C})
# message(NOTICE ${SOURCES_CPP})
# message(NOTICE ${SOURCES})

#list(FILTER SOURCES EXCLUDE REGEX "src/.*test\\.c$")    # Exclude *test.c
list(FILTER SOURCES EXCLUDE REGEX "~$") # Exclude backup files

add_executable(${PRJ_NAME} ${SOURCES})

# target_link_libraries(${PRJ_NAME} PRIVATE raylib)
target_link_libraries(${PRJ_NAME} PRIVATE JsonCpp::JsonCpp)
target_link_libraries(${PRJ_NAME} PRIVATE cpputest::cpputest)
target_link_libraries(${PRJ_NAME} PRIVATE glm::glm)
target_link_libraries(${PRJ_NAME} PRIVATE glad::glad)
target_link_libraries(${PRJ_NAME} PRIVATE glfw)
target_link_libraries(${PRJ_NAME} PRIVATE Freetype::Freetype)
target_link_libraries(${PRJ_NAME} PRIVATE PNG::PNG)
target_link_libraries(${PRJ_NAME} PRIVATE JPEG::JPEG)
target_link_libraries(${PRJ_NAME} PRIVATE libnoise::libnoise)
target_link_libraries(${PRJ_NAME} PRIVATE imgui::imgui)
target_link_libraries(${PRJ_NAME} PRIVATE imguizmo::imguizmo)

install(TARGETS ${PRJ_NAME} DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
)

add_definitions(-DBINARY_DIR="${CMAKE_CURRENT_BINARY_DIR}")
add_definitions(-DPROJECT_DIR="${PROJECT_SOURCE_DIR}")