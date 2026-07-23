set(NAME demo)
set(TARGET "${demo}_launcher")

file(GLOB_RECURSE SOURCES_CPP "./*.cpp")

include_directories("${PROJECT_SOURCE_DIR}/src")

add_executable(${TARGET} ${SOURCES_CPP})

target_link_libraries(${TARGET} PRIVATE engine)
target_link_libraries(${TARGET} PRIVATE game)

install(TARGETS ${TARGET} DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
)