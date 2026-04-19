cmake_minimum_required(VERSION 3.10)
project(MatrixMultiplicationOpenMP)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)

add_executable(matrix_mult src/matrix_mult.cpp)
target_link_libraries(matrix_mult PRIVATE OpenMP::OpenMP_CXX)

set_target_properties(matrix_mult PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        target_compile_options(matrix_mult PRIVATE /O2 /EHsc)
    else()
        target_compile_options(matrix_mult PRIVATE -O3)
    endif()
elseif(MSVC)
    target_compile_options(matrix_mult PRIVATE /EHsc)
endif()

enable_testing()
add_test(NAME RunMatrixMultOpenMP
         COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_SOURCE_DIR} $<TARGET_FILE:matrix_mult>)
