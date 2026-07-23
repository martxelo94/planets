set(TARGET game)
set(LIBRARY "lib_${TARGET}")

file(GLOB_RECURSE SOURCES_CPP "./*.cpp")

include_directories("${PROJECT_SOURCE_DIR}/src")

add_library(${LIBRARY} ${SOURCES_CPP})
target_link_libraries(${LIBRARY} PRIVATE lib_engine)


add_executable(${TARGET} ${SOURCES_CPP})
target_link_libraries(${TARGET} PRIVATE lib_engine)


install(TARGETS ${TARGET} DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
)