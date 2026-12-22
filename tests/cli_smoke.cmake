if(NOT DEFINED COURSE_EXE)
    message(FATAL_ERROR "COURSE_EXE is required")
endif()

set(input "${CMAKE_CURRENT_BINARY_DIR}/course_smoke_input.txt")
file(WRITE "${input}" "7 2\n")
execute_process(
    COMMAND "${COURSE_EXE}" basics 5
    INPUT_FILE "${input}"
    OUTPUT_VARIABLE output
    RESULT_VARIABLE status
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT status EQUAL 0 OR NOT output STREQUAL "integer=3 real=3.500")
    message(FATAL_ERROR "Valid input: status=${status}, output=${output}")
endif()

file(WRITE "${input}" "bad\n")
execute_process(
    COMMAND "${COURSE_EXE}" basics 5
    INPUT_FILE "${input}"
    OUTPUT_VARIABLE output
    RESULT_VARIABLE status
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT status EQUAL 2 OR NOT output STREQUAL "ERROR")
    message(FATAL_ERROR "Invalid input: status=${status}, output=${output}")
endif()

execute_process(
    COMMAND "${COURSE_EXE}" missing 1
    OUTPUT_VARIABLE output
    RESULT_VARIABLE status
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT status EQUAL 1 OR NOT output STREQUAL "UNKNOWN")
    message(FATAL_ERROR "Unknown module: status=${status}, output=${output}")
endif()
