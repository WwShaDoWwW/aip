cmake_minimum_required(VERSION 3.10)

# проект только на C++ (CXX), компилятор C не используется
project(BasicUT LANGUAGES CXX)

# стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# исходники в UTF-8 (комментарии на русском)
if(MSVC)
    add_compile_options(/utf-8)
endif()

# CTest нужен для запуска тестов командой ctest
include(CTest)

set(BasicUT_SRCS
    src/main.cpp
    src/Converter.cpp
    src/Converter.h
    src/MassConverter.cpp
    src/MassConverter.h
)

# собрать из исходников программу
add_executable(BasicUT
	${BasicUT_SRCS}
)

# Tests
set(BasicUT_TESTS_SRCS
    tests/testMain.cpp
    src/Converter.cpp
    src/MassConverter.cpp
)


# отдельная программа с тестами (без main.cpp приложения)
add_executable(BasicUTRunner
    ${BasicUT_TESTS_SRCS}
)

add_test(NAME BasicUTRunner COMMAND BasicUTRunner)
