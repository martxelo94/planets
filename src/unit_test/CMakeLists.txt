set(TARGET tests)

file(GLOB_RECURSE SOURCES_CPP "./*.cpp")

include_directories("${PROJECT_SOURCE_DIR}/src")

find_package(CppUTest REQUIRED)

add_executable(${TARGET} ${SOURCES_CPP})

target_link_libraries(${TARGET} PRIVATE cpputest::cpputest)
target_link_libraries(${TARGET} PRIVATE lib_engine)
target_link_libraries(${TARGET} PRIVATE lib_game)

add_test(NAME ${TARGET} COMMAND ${TARGET})


install(TARGETS ${TARGET} DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
)