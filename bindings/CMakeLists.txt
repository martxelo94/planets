set(TARGET bindings)
set(LIBRARY "lib_${TARGET}")

file(GLOB_RECURSE SOURCES_CPP "*.cpp")

find_package(imgui REQUIRED)
find_package(imguizmo REQUIRED)
find_package(glad REQUIRED)
find_package(glfw3 REQUIRED)

add_library(${LIBRARY} SHARED ${SOURCES_CPP})

target_link_libraries(${LIBRARY} PUBLIC imgui::imgui)
target_link_libraries(${LIBRARY} PUBLIC imguizmo::imguizmo)
target_link_libraries(${LIBRARY} PRIVATE glad::glad)
target_link_libraries(${LIBRARY} PRIVATE glfw)

target_include_directories(${LIBRARY} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
