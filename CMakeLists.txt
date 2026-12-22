cmake_minimum_required(VERSION 3.21)
project(CppCoursework VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(course_lessons
    src/catalog.cpp
    src/basics.cpp
    src/decisions.cpp
    src/sequences.cpp
    src/containers.cpp
    src/references.cpp
    src/pointers.cpp
    src/ownership.cpp
    src/overloads.cpp
    src/dispatcher.cpp
    src/loading_bay.cpp
    src/legacy_bay.cpp
    src/review.cpp
)
target_include_directories(course_lessons PUBLIC include)

if(MSVC)
    target_compile_options(course_lessons PUBLIC /W4 /permissive- /utf-8)
else()
    target_compile_options(course_lessons PUBLIC -Wall -Wextra -Wpedantic)
endif()

add_executable(cpp_course app/main.cpp)
target_link_libraries(cpp_course PRIVATE course_lessons)

include(CTest)
if(BUILD_TESTING)
    add_executable(course_tests tests/course_tests.cpp)
    target_link_libraries(course_tests PRIVATE course_lessons)
    add_test(NAME course_cases
        COMMAND course_tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/cases.tsv")
    add_test(NAME cli_smoke
        COMMAND "${CMAKE_COMMAND}" "-DCOURSE_EXE=$<TARGET_FILE:cpp_course>"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_smoke.cmake")
endif()
