# Лабораторная работа №1. EnvironmentTest

Ташкинов Роман Александрович, группа 1ИВТ2

Вариант 1

Репозиторий: https://github.com/WwShaDoWwW/aip

## Окружение

|Что|Версия|
|:---|:---|
|ОС|Windows 11 Pro|
|VS Code|1.147.0|
|CMake|4.4.4|
|Компилятор|MSVC 19.44 (Build Tools 2022)|
|Git|2.56.1|

В VS Code поставил расширения C/C++, C/C++ Extension Pack, C/C++ Themes, clangd, CMake, CMake Tools.

## Общая часть

### 1. Сборка и запуск EnvironmentTest

Открыл папку EnvironmentTest в VS Code, сделал Configure и Build.

Вывод конфигурации CMake:

```
-- Building for: Visual Studio 17 2022
-- Selecting Windows SDK version 10.0.26100.0 to target Windows 10.0.26200.
-- The CXX compiler identification is MSVC 19.44.35230.0
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/14.44.35207/bin/Hostx64/x64/cl.exe - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring done (14.3s)
-- Generating done (0.1s)
-- Build files have been written to: C:/Users/1/aip/EnvironmentTest/build
```

Вывод программы:

```
EnvironmentTest OK
```

### 2. Сборка из терминала

```
cmake -S . -B build
cmake --build build
```

```
MSBuild version 17.14.60+43b635718 for .NET Framework

  1>Checking Build System
  Building Custom Rule C:/Users/1/aip/EnvironmentTest/CMakeLists.txt
  main.cpp
  EnvironmentTest.vcxproj -> C:\Users\1\aip\EnvironmentTest\build\Debug\EnvironmentTest.exe
```

Исполняемый файл лежит в `build\Debug\EnvironmentTest.exe` (на Windows exe кладется в папку Debug или Release).

```
> .\build\Debug\EnvironmentTest.exe
EnvironmentTest OK
```

### 3. .gitignore

Добавил в корень репозитория .gitignore:

```
build/
```

После этого git status не показывает файлы из build.

### 4. Коммит

Сделал commit и push в свой репозиторий.

## Вариант 1

### 1. Информация о сборке

Изменил main.cpp, теперь программа выводит компилятор, стандарт, тип сборки и разрядность.

```cpp
// iostream - стандартная библиотека C++ для вывода в консоль (std::cout)
#include <iostream>

// main - с этой функции начинается программа
int main()
{
    // std::cout - вывод на экран, std::endl - перевод строки
    std::cout << "EnvironmentTest OK" << std::endl;

    // компилятор
// #if выполняется ДО компиляции: в exe попадает только одна ветка.
// каждый компилятор сам объявляет свой макрос (__clang__, __GNUC__, _MSC_VER)
#if defined(__clang__)
    std::cout << "Compiler: Clang " << __clang_major__ << "." << __clang_minor__ << "." << __clang_patchlevel__ << std::endl;
#elif defined(__GNUC__)
    std::cout << "Compiler: GCC " << __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__ << std::endl;
#elif defined(_MSC_VER)
    std::cout << "Compiler: MSVC " << _MSC_VER << " (" << _MSC_FULL_VER << ")" << std::endl;
#else
    std::cout << "Compiler: unknown" << std::endl;
#endif

    // стандарт
    // __cplusplus - номер стандарта: 201703 значит C++17
    std::cout << "C++ standard: " << __cplusplus << std::endl;

    // тип сборки
// макрос NDEBUG есть только в сборке Release
#ifdef NDEBUG
    std::cout << "Build: Release" << std::endl;
#else
    std::cout << "Build: Debug" << std::endl;
#endif

    // sizeof(void*) - размер указателя в байтах, * 8 - переводим в биты
    std::cout << "Platform: " << sizeof(void*) * 8 << " bit" << std::endl;

    // 0 - программа завершилась без ошибок
    return 0;
}
```

clang проверяется первым, потому что он тоже определяет `__GNUC__`.

Для MSVC пришлось добавить флаг `/Zc:__cplusplus`, без него `__cplusplus` всегда 199711.

### 2. C++17

В CMakeLists.txt добавил:

```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
```

и флаг для MSVC:

```cmake
if(MSVC)
    target_compile_options(EnvironmentTest PRIVATE /Zc:__cplusplus)
endif()
```

До этого выводилось `C++ standard: 201402` (MSVC по умолчанию C++14), после стало `201703`.

### 3. Debug и Release

```
cmake --build build --config Debug
cmake --build build --config Release
```

Debug:

```
EnvironmentTest OK
Compiler: MSVC 1944 (194435230)
C++ standard: 201703
Build: Debug
Platform: 64 bit
```

Release:

```
EnvironmentTest OK
Compiler: MSVC 1944 (194435230)
C++ standard: 201703
Build: Release
Platform: 64 bit
```

Отличается только Build, потому что в Release определяется NDEBUG.

## Скриншоты вывода

Debug и Release:

![Вывод EnvironmentTest](./images/run.png "EnvironmentTest")
