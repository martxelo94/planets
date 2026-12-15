set(NAME tests)
set(TARGET "${NAME}_launcher")

file(GLOB_RECURSE SOURCES_CPP "./*.cpp")
print_sources_cpp(${NAME} "${SOURCES_CPP}")

include_directories("."
        "${PROJECT_SOURCE_DIR}/src"
)

find_package(CppUTest REQUIRED)

add_executable(${TARGET} ${SOURCES_CPP})

target_link_libraries(${TARGET} PRIVATE cpputest::cpputest)
target_link_libraries(${TARGET} PRIVATE engine)
target_link_libraries(${TARGET} PRIVATE game)
target_link_libraries(${TARGET} PRIVATE demo)

add_test(NAME ${TARGET} COMMAND ${TARGET})


install(TARGETS ${TARGET} DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
)
