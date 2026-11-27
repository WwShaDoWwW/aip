cmake_minimum_required(VERSION 3.10)

project(EnvironmentTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EnvironmentTest_SRC
    src/main.cpp
)

add_executable(EnvironmentTest
    ${EnvironmentTest_SRC}
)

if(MSVC)
    target_compile_options(EnvironmentTest PRIVATE /Zc:__cplusplus)
endif()
