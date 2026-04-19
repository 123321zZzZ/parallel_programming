cmake_minimum_required(VERSION 3.10)
project(MatrixMultiplicationMPI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    set(MSMPI_ROOT "C:/Program Files (x86)/Microsoft SDKs/MPI")
    set(MSMPI_RUNTIME "C:/Program Files/Microsoft MPI")

    if(EXISTS "${MSMPI_ROOT}/Include/mpi.h")
        set(MPI_CXX_HEADER_DIR "${MSMPI_ROOT}/Include")
        set(MPI_CXX_LIB_NAMES msmpi)
        set(MPI_msmpi_LIBRARY "${MSMPI_ROOT}/Lib/x64/msmpi.lib")
    endif()

    if(EXISTS "${MSMPI_RUNTIME}/Bin/mpiexec.exe")
        set(MPIEXEC_EXECUTABLE "${MSMPI_RUNTIME}/Bin/mpiexec.exe")
    endif()
endif()

find_package(MPI REQUIRED)

add_executable(matrix_mult src/matrix_mult.cpp)
target_link_libraries(matrix_mult PRIVATE MPI::MPI_CXX)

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
add_test(NAME RunMatrixMultMPI
         COMMAND ${MPIEXEC_EXECUTABLE} ${MPIEXEC_NUMPROC_FLAG} 1 $<TARGET_FILE:matrix_mult>
         WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
