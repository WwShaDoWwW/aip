cmake_minimum_required(VERSION 3.10)

project(EnvironmentTest)

# Стандарт C++17, без расширений компилятора
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(EnvironmentTest_SRC
    src/main.cpp
)

add_executable(EnvironmentTest
    ${EnvironmentTest_SRC}
)

if(MSVC)
    # /Zc:__cplusplus -- без него MSVC всегда сообщает __cplusplus = 199711L
    # /utf-8          -- исходники в кодировке UTF-8
    target_compile_options(EnvironmentTest PRIVATE /Zc:__cplusplus /utf-8)
endif()
