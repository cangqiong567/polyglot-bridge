cmake_minimum_required(VERSION 3.10)
project(polylink-compute VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Library
add_library(polylink_compute SHARED
    src/matrix.c
    src/signal.c
    src/image.c
)

target_include_directories(polylink_compute
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

if(WIN32)
    set_target_properties(polylink_compute PROPERTIES
        PREFIX ""
        SUFFIX ".dll"
    )
endif()

# Tests
enable_testing()

add_executable(test_matrix tests/test_matrix.c)
target_link_libraries(test_matrix polylink_compute)
add_test(NAME matrix_test COMMAND test_matrix)

add_executable(test_signal tests/test_signal.c)
target_link_libraries(test_signal polylink_compute)
add_test(NAME signal_test COMMAND test_signal)

add_executable(test_image tests/test_image.c)
target_link_libraries(test_image polylink_compute)
add_test(NAME image_test COMMAND test_image)
