cmake_minimum_required(VERSION 3.10)

# проект только на C++ (CXX), компилятор C не используется
project(EnvironmentTest LANGUAGES CXX)

# стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# исходники в UTF-8 (комментарии на русском)
if(MSVC)
    add_compile_options(/utf-8)
endif()

set(EnvironmentTest_SRC
    src/main.cpp
)

# собрать из исходников программу
add_executable(EnvironmentTest
    ${EnvironmentTest_SRC}
)

# чтобы MSVC показывал настоящий номер стандарта
if(MSVC)
    target_compile_options(EnvironmentTest PRIVATE /Zc:__cplusplus)
endif()
