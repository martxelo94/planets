cmake_minimum_required(VERSION 3.15)
project(planetas)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib REQUIRED)
find_package(jsoncpp REQUIRED)
find_package(CppUTest REQUIRED)

include_directories("CUnit" "src")

file(GLOB_RECURSE SOURCES_C "src/*.c")
file(GLOB_RECURSE SOURCES_CPP "src/*.cpp")

set(SOURCES)
list(APPEND SOURCES ${SOURCES_CPP})
list(APPEND SOURCES ${SOURCES_C})

message(NOTICE "HELOOOOOOO")
message(NOTICE ${SOURCES_C})
message(NOTICE ${SOURCES_CPP})
message(NOTICE ${SOURCES})

#list(FILTER SOURCES EXCLUDE REGEX "src/.*test\\.c$")    # Exclude *test.c
list(FILTER SOURCES EXCLUDE REGEX "~$")                 # Exclude backup files

add_executable(planetas ${SOURCES})

target_link_libraries(planetas PRIVATE raylib)
target_link_libraries(planetas PRIVATE JsonCpp::JsonCpp)
target_link_libraries(planetas PRIVATE cpputest::cpputest)

install(TARGETS planetas DESTINATION "."
        RUNTIME DESTINATION bin
        ARCHIVE DESTINATION lib
        LIBRARY DESTINATION lib
        )
        