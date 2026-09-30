cmake_minimum_required(VERSION 3.18)
project(ircc LANGUAGES C CXX)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

add_executable(ircc src/main.cpp)
target_compile_features(ircc PRIVATE cxx_std_17)
set_target_properties(ircc PROPERTIES PUBLIC_HEADER src/ircc.h)
add_library(ircc_headers INTERFACE)
configure_file(src/ircc.h "${CMAKE_CURRENT_BINARY_DIR}/include/ircc/ircc.h" COPYONLY)
target_include_directories(ircc_headers INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_BINARY_DIR}/include")

include(GNUInstallDirs)

install(TARGETS ircc 
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ircc
)

include(CTest)
option(IRCC_BUILD_TESTS "Build ircc resource and CLI tests" ${BUILD_TESTING})
if(IRCC_BUILD_TESTS)
    add_subdirectory(test)
endif()
