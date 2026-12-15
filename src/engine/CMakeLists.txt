set(NAME engine)
set(LIBRARY ${NAME})

file(GLOB_RECURSE SOURCES_CPP "*.cpp")
print_sources_cpp(${NAME} "${SOURCES_CPP}")

include_directories("${PROJECT_SOURCE_DIR}/src/bindings")

find_package(jsoncpp QUIET)
find_package(glm QUIET)
find_package(glad QUIET)
find_package(glfw3 QUIET)
find_package(Freetype QUIET)
find_package(PNG QUIET)
find_package(JPEG QUIET)
find_package(TIFF QUIET)
find_package(libnoise QUIET)

add_library(${LIBRARY} STATIC ${SOURCES_CPP})
# add_library(${LIBRARY} SHARED ${SOURCES_CPP})

target_link_libraries(${LIBRARY} PUBLIC JsonCpp::JsonCpp)
target_link_libraries(${LIBRARY} PUBLIC glm::glm)
target_link_libraries(${LIBRARY} PUBLIC glad::glad)
target_link_libraries(${LIBRARY} PUBLIC glfw)
target_link_libraries(${LIBRARY} PRIVATE Freetype::Freetype)
target_link_libraries(${LIBRARY} PRIVATE PNG::PNG)
target_link_libraries(${LIBRARY} PRIVATE JPEG::JPEG)
target_link_libraries(${LIBRARY} PRIVATE TIFF::TIFF)
target_link_libraries(${LIBRARY} PUBLIC libnoise::libnoise)

target_link_libraries(${LIBRARY} PUBLIC bindings)

target_include_directories(${LIBRARY} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_precompile_headers(${LIBRARY} PUBLIC stdafx.hpp)

add_definitions(-DPROJECT_DIR="${PROJECT_SOURCE_DIR}")