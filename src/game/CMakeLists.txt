set(NAME game)
set(LIBRARY ${NAME})
set(TARGET "${NAME}_launcher")

file(GLOB_RECURSE SOURCES_CPP "./*.cpp")
print_sources_cpp(${NAME} "${SOURCES_CPP}")

include_directories("${PROJECT_SOURCE_DIR}/src")

add_library(${LIBRARY} STATIC ${SOURCES_CPP})
# add_library(${LIBRARY} SHARED ${SOURCES_CPP})
target_link_libraries(${LIBRARY} PUBLIC engine)


add_executable(${TARGET} ${SOURCES_CPP})
target_link_libraries(${TARGET} PRIVATE engine)


install(TARGETS ${TARGET} DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
)