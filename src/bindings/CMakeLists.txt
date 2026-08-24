set(NAME bindings)
set(LIBRARY ${NAME})

file(GLOB_RECURSE SOURCES_CPP "impl/*.cpp")

find_package(imgui REQUIRED)
find_package(imguizmo REQUIRED)
find_package(glad REQUIRED)
find_package(glfw3 REQUIRED)

add_library(${LIBRARY} STATIC ${SOURCES_CPP})
# add_library(${LIBRARY} SHARED ${SOURCES_CPP})

target_link_libraries(${LIBRARY} PRIVATE imgui::imgui)
target_link_libraries(${LIBRARY} PUBLIC imguizmo::imguizmo)
target_link_libraries(${LIBRARY} PRIVATE glad::glad)
target_link_libraries(${LIBRARY} PRIVATE glfw)

# include_directories(imgui)

target_include_directories(${LIBRARY} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

# target_compile_options(${LIBRARY} PRIVATE -fPIC)
set_property(TARGET ${LIBRARY} PROPERTY POSITION_INDEPENDENT_CODE ON)
# link_libraries(imgui::imgui)
# link_libraries(imguizmo::imguizmo)
# link_libraries(glad::glad)
# link_libraries(glfw)
# include_directories(${CMAKE_CURRENT_SOURCE_DIR})
