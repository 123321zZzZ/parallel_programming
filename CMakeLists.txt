cmake_minimum_required(VERSION 3.10)
project(MatrixMultiplication)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основная программа
add_executable(matrix_mult src/matrix_mult.cpp)

# Установить рабочую директорию в корень проекта при запуске через ctest
set_target_properties(matrix_mult PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

# Оптимизация для релизной сборки
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        target_compile_options(matrix_mult PRIVATE /O2)
    else()
        target_compile_options(matrix_mult PRIVATE -O3)
    endif()
endif()

# Добавляем тест для запуска программы
enable_testing()
add_test(NAME RunMatrixMult 
         COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_SOURCE_DIR} $<TARGET_FILE:matrix_mult>)
