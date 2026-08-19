cmake_minimum_required(VERSION 3.10)
project(ircc_tests LANGUAGES C CXX)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_program(IRCC_EXECUTABLE NAMES ircc)
if(NOT IRCC_EXECUTABLE)
    message(FATAL_ERROR "Could not find the ircc executable")
endif()

find_path(IRCC_INCLUDE_DIR NAMES ircc/ircc.h)
if(NOT IRCC_INCLUDE_DIR)
    message(FATAL_ERROR "Could not find the ircc/ircc.h public header")
endif()

set(RESOURCE_MANIFEST "${CMAKE_CURRENT_SOURCE_DIR}/resources.txt")
execute_process(
    COMMAND "${IRCC_EXECUTABLE}" --sources-cmake "${RESOURCE_MANIFEST}"
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    RESULT_VARIABLE IRCC_SOURCES_RESULT
    OUTPUT_VARIABLE RESOURCE_LIST
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT IRCC_SOURCES_RESULT EQUAL 0)
    message(FATAL_ERROR "ircc failed to read ${RESOURCE_MANIFEST}")
endif()

set(RESOURCE_DEPENDENCIES)
foreach(RESOURCE IN LISTS RESOURCE_LIST)
    get_filename_component(
        RESOURCE_ABSOLUTE "${RESOURCE}" ABSOLUTE
        BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}"
    )
    list(APPEND RESOURCE_DEPENDENCIES "${RESOURCE_ABSOLUTE}")
endforeach()

set(GENERATED_CPP "${CMAKE_CURRENT_BINARY_DIR}/ircc_resources.gen.cpp")
add_custom_command(
    OUTPUT "${GENERATED_CPP}"
    COMMAND "${IRCC_EXECUTABLE}" "${RESOURCE_MANIFEST}" -o "${GENERATED_CPP}"
    DEPENDS "${IRCC_EXECUTABLE}" "${RESOURCE_MANIFEST}" ${RESOURCE_DEPENDENCIES}
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM
)

set(GENERATED_C "${CMAKE_CURRENT_BINARY_DIR}/ircc_resources.gen.c")
add_custom_command(
    OUTPUT "${GENERATED_C}"
    COMMAND "${IRCC_EXECUTABLE}" "${RESOURCE_MANIFEST}" -o "${GENERATED_C}" --c_only
    DEPENDS "${IRCC_EXECUTABLE}" "${RESOURCE_MANIFEST}" ${RESOURCE_DEPENDENCIES}
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM
)

add_executable(ircc_cpp_tests main.cpp "${GENERATED_CPP}")
target_include_directories(ircc_cpp_tests PRIVATE "${IRCC_INCLUDE_DIR}" .)

add_executable(ircc_c_tests main.c "${GENERATED_C}")
target_include_directories(ircc_c_tests PRIVATE "${IRCC_INCLUDE_DIR}")

enable_testing()
add_test(NAME ircc_cpp_tests COMMAND ircc_cpp_tests)
add_test(NAME ircc_c_tests COMMAND ircc_c_tests)
add_test(
    NAME ircc_short_rebuild_flag
    COMMAND "${IRCC_EXECUTABLE}" -n "${RESOURCE_MANIFEST}" -o "${GENERATED_CPP}"
)
set_tests_properties(
    ircc_short_rebuild_flag
    PROPERTIES
        PASS_REGULAR_EXPRESSION "yes|no"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
add_test(
    NAME ircc_keys_without_output
    COMMAND "${IRCC_EXECUTABLE}" -k "${RESOURCE_MANIFEST}"
)
set_tests_properties(
    ircc_keys_without_output
    PROPERTIES
        PASS_REGULAR_EXPRESSION "/hello"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
add_test(
    NAME ircc_missing_manifest
    COMMAND "${IRCC_EXECUTABLE}"
            "${CMAKE_CURRENT_BINARY_DIR}/missing-resources.txt"
            -o "${CMAKE_CURRENT_BINARY_DIR}/missing.gen.cpp"
)
set_tests_properties(ircc_missing_manifest PROPERTIES WILL_FAIL TRUE)
