cmake_minimum_required(VERSION 3.14)
project(polylink-cpp-compute LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find the C compute library
find_library(POLYLINK_COMPUTE_LIB polylink_compute
    PATHS "${CMAKE_SOURCE_DIR}/../../c/build"
    REQUIRED
)

# Header-only C++ wrappers — no compilation needed for the wrappers themselves

# Example
add_executable(polylink-demo examples/demo.cpp)
target_include_directories(polylink-demo
    PRIVATE
        include
        ${CMAKE_SOURCE_DIR}/../../c/include
)
target_link_libraries(polylink-demo PRIVATE ${POLYLINK_COMPUTE_LIB})

# Tests (using CTest)
enable_testing()

add_executable(test-matrix tests/test_matrix.cpp)
target_include_directories(test-matrix
    PRIVATE
        include
        ${CMAKE_SOURCE_DIR}/../../c/include
)
target_link_libraries(test-matrix PRIVATE ${POLYLINK_COMPUTE_LIB})
add_test(NAME MatrixTest COMMAND test-matrix)
