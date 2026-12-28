cmake_minimum_required(VERSION 3.18)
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

if(NOT TARGET ircc)
    find_program(IRCC_EXECUTABLE NAMES ircc REQUIRED)
    add_executable(ircc IMPORTED GLOBAL)
    set_target_properties(ircc PROPERTIES IMPORTED_LOCATION "${IRCC_EXECUTABLE}")
    find_path(IRCC_INCLUDE_DIR NAMES ircc/ircc.h REQUIRED)
    add_library(ircc_headers INTERFACE)
    target_include_directories(ircc_headers INTERFACE "${IRCC_INCLUDE_DIR}")
endif()
set(RESOURCE_MANIFEST "${CMAKE_CURRENT_SOURCE_DIR}/resources.txt")
include("${CMAKE_CURRENT_LIST_DIR}/../cmake/IrccResources.cmake")
ircc_resources(GENERATED_CPP)
ircc_resources(GENERATED_C C_ONLY)

add_executable(ircc_cpp_tests main.cpp "${GENERATED_CPP}")
target_link_libraries(ircc_cpp_tests PRIVATE ircc_headers)
target_include_directories(ircc_cpp_tests PRIVATE .)

add_executable(ircc_c_tests main.c "${GENERATED_C}")
target_link_libraries(ircc_c_tests PRIVATE ircc_headers)

# Two manifests of each language must coexist in this directory.
ircc_resources(ESCAPED_CPP MANIFEST escaped-resources.txt)
ircc_resources(ESCAPED_C C_ONLY MANIFEST escaped-resources.txt)
ircc_resources(ESCAPED_CPP_AGAIN MANIFEST escaped-resources.txt)
if(NOT ESCAPED_CPP STREQUAL ESCAPED_CPP_AGAIN)
    message(FATAL_ERROR "Repeated manifest must reuse its generated source")
endif()
add_executable(ircc_escaped_cpp_tests escaped_keys.c "${ESCAPED_CPP}")
target_link_libraries(ircc_escaped_cpp_tests PRIVATE ircc_headers)
add_executable(ircc_escaped_c_tests escaped_keys.c "${ESCAPED_C}")
target_link_libraries(ircc_escaped_c_tests PRIVATE ircc_headers)

enable_testing()
add_test(NAME ircc_cpp_tests COMMAND ircc_cpp_tests)
add_test(NAME ircc_c_tests COMMAND ircc_c_tests)
add_test(
    NAME ircc_short_rebuild_flag
    COMMAND $<TARGET_FILE:ircc> -n "${RESOURCE_MANIFEST}" -o "${GENERATED_CPP}"
)
set_tests_properties(
    ircc_short_rebuild_flag
    PROPERTIES
        PASS_REGULAR_EXPRESSION "yes|no"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
add_test(
    NAME ircc_keys_without_output
    COMMAND $<TARGET_FILE:ircc> -k "${RESOURCE_MANIFEST}"
)
set_tests_properties(
    ircc_keys_without_output
    PROPERTIES
        PASS_REGULAR_EXPRESSION "/hello"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
add_test(
    NAME ircc_missing_manifest
    COMMAND $<TARGET_FILE:ircc>
            "${CMAKE_CURRENT_BINARY_DIR}/missing-resources.txt"
            -o "${CMAKE_CURRENT_BINARY_DIR}/missing.gen.cpp"
)
set_tests_properties(ircc_missing_manifest PROPERTIES WILL_FAIL TRUE)

add_test(NAME ircc_escaped_cpp_tests COMMAND ircc_escaped_cpp_tests)
add_test(NAME ircc_escaped_c_tests COMMAND ircc_escaped_c_tests)
add_test(NAME ircc_rebuild_inventory
    COMMAND "${CMAKE_COMMAND}"
        "-DIRCC=$<TARGET_FILE:ircc>"
        "-DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/rebuild-inventory"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/rebuild_needed.cmake")
