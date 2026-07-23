set(TARGET engine)
set(LIBRARY "lib_${TARGET}")

file(GLOB_RECURSE SOURCES_CPP "*.cpp")

include_directories("." "${PROJECT_SOURCE_DIR}/bindings/src")

find_package(jsoncpp REQUIRED)
find_package(glm REQUIRED)
find_package(glad REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Freetype REQUIRED)
find_package(PNG REQUIRED)
find_package(JPEG REQUIRED)
find_package(libnoise REQUIRED)

add_library(${LIBRARY} SHARED ${SOURCES_CPP})

target_link_libraries(${LIBRARY} PRIVATE JsonCpp::JsonCpp)
target_link_libraries(${LIBRARY} PUBLIC glm::glm)
target_link_libraries(${LIBRARY} PUBLIC glad::glad)
target_link_libraries(${LIBRARY} PUBLIC glfw)
target_link_libraries(${LIBRARY} PRIVATE Freetype::Freetype)
target_link_libraries(${LIBRARY} PRIVATE PNG::PNG)
target_link_libraries(${LIBRARY} PRIVATE JPEG::JPEG)
target_link_libraries(${LIBRARY} PUBLIC libnoise::libnoise)

target_link_libraries(${LIBRARY} PRIVATE lib_bindings)

target_include_directories(${LIBRARY} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_precompile_headers(${LIBRARY} PUBLIC ./stdafx.hpp)

add_definitions(-DPROJECT_DIR="${PROJECT_SOURCE_DIR}")