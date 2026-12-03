cmake_minimum_required(VERSION 3.10)

# проект только на C++
project(Benchmark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# исходники в UTF-8 (комментарии на русском)
if(MSVC)
    add_compile_options(/utf-8)
endif()

include(CTest)

set(Benchmark_SRCS
    src/main.cpp
    src/Timer.cpp
    src/Timer.h
    src/Sorting.h
)

add_executable(Benchmark
    ${Benchmark_SRCS}
)

# Tests
set(BenchmarkUT_SRCS
    tests/testMain.cpp
    src/Timer.cpp
    src/Sorting.h
)

add_executable(BenchmarkUTRunner
    ${BenchmarkUT_SRCS}
)

# запуск тестов через ctest
add_test(NAME BenchmarkUTRunner COMMAND BenchmarkUTRunner)
