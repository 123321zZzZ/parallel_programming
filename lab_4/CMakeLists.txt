cmake_minimum_required(VERSION 3.18)
project(MatrixMultiplicationCUDA LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CUDA_STANDARD 17)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)

find_package(CUDAToolkit REQUIRED)

add_executable(matrix_mult src/matrix_mult.cu)
target_link_libraries(matrix_mult PRIVATE CUDA::cudart)

set_target_properties(matrix_mult PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    CUDA_SEPARABLE_COMPILATION ON
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        target_compile_options(matrix_mult PRIVATE
            $<$<COMPILE_LANGUAGE:CXX>:/O2 /EHsc>
            $<$<COMPILE_LANGUAGE:CUDA>:-O3>
        )
    else()
        target_compile_options(matrix_mult PRIVATE -O3)
    endif()
elseif(MSVC)
    target_compile_options(matrix_mult PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/EHsc>)
endif()

enable_testing()
add_test(NAME RunMatrixMultCUDA
         COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_SOURCE_DIR} $<TARGET_FILE:matrix_mult>)
