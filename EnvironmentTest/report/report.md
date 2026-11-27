# Отчёт по лабораторной работе №1 «EnvironmentTest — настройка окружения»

| Поле | Значение |
|:---|:---|
| ФИО студента | Ташкинов Роман Александрович |
| Группа | 1ИВТ2 |
| Номер работы | 1 (EnvironmentTest) |
| Вариант | 1 (информация о сборке) |
| Репозиторий | <https://github.com/WwShaDoWwW/aip> |

## Окружение

|Компонент|Версия|
|:---|:---|
|ОС|Windows 11 Pro (10.0.26200)|
|Редактор|Visual Studio Code 1.147.0|
|Расширения vscode|C/C++, C/C++ Extension Pack, C/C++ Themes, clangd, CMake, CMake Tools|
|CMake|4.4.4|
|Компилятор|MSVC 19.44.35230.0 (Visual Studio Build Tools 2022, «Desktop development with C++»)|
|Генератор CMake|Visual Studio 17 2022|
|Git|2.56.1.windows.1|

## Общая часть

### Задание 1. Конфигурация, сборка и запуск EnvironmentTest

Исходный код приложения `src/main.cpp`:

```cpp
#include <iostream>

int main()
{
    std::cout << "EnvironmentTest OK" << std::endl;

    return 0;
}
```

Правила сборки `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.10)

project(EnvironmentTest)

set(EnvironmentTest_SRC
    src/main.cpp
)

add_executable(EnvironmentTest
    ${EnvironmentTest_SRC}
)
```

Вывод конфигурации CMake:

```
-- Building for: Visual Studio 17 2022
-- Selecting Windows SDK version 10.0.26100.0 to target Windows 10.0.26200.
-- The C compiler identification is MSVC 19.44.35230.0
-- The CXX compiler identification is MSVC 19.44.35230.0
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Check for working C compiler: C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/14.44.35207/bin/Hostx64/x64/cl.exe - skipped
-- Detecting C compile features
-- Detecting C compile features - done
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: C:/Program Files (x86)/Microsoft Visual Studio/2022/BuildTools/VC/Tools/MSVC/14.44.35207/bin/Hostx64/x64/cl.exe - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring done (14.3s)
-- Generating done (0.1s)
-- Build files have been written to: C:/Users/1/aip/EnvironmentTest/build
```

Вывод приложения:

```
EnvironmentTest OK
```

### Задание 2. Сборка и запуск из терминала

Команды выполнялись в PowerShell из папки `EnvironmentTest`:

```powershell
cmake -S . -B build
cmake --build build
.\build\Debug\EnvironmentTest.exe
```

Вывод сборки:

```
MSBuild version 17.14.60+43b635718 for .NET Framework

  1>Checking Build System
  Building Custom Rule C:/Users/1/aip/EnvironmentTest/CMakeLists.txt
  main.cpp
  EnvironmentTest.vcxproj -> C:\Users\1\aip\EnvironmentTest\build\Debug\EnvironmentTest.exe
```

Вывод приложения и код завершения:

```
EnvironmentTest OK
exit=0
```

Расположение исполняемого файла (Windows): `EnvironmentTest\build\Debug\EnvironmentTest.exe`.
Генератор Visual Studio — многоконфигурационный, поэтому файлы попадают в подпапку с именем конфигурации (`Debug` по умолчанию, `Release` при `cmake --build build --config Release`).

### Задание 3. Файл .gitignore

В корень репозитория добавлен файл `.gitignore`:

```
build/
```

Правило `build/` без косой черты в начале действует на любом уровне вложенности, поэтому исключает папку `build` у всех работ (`EnvironmentTest/build`, `BasicUT/build` и т. д.).
После сборки `git status --short` пустой — файлы сборки Git не показывает.

### Задание 4. Фиксация изменений

Изменения зафиксированы и отправлены в личный репозиторий:

```powershell
git add -A
git commit -m "EnvironmentTest: общая часть, отчёт"
git push origin main
```

## Вариант 1. Информация о сборке

### Задание 1. Вывод информации о сборке

Приложение помимо строки `EnvironmentTest OK` выводит имя и версию компилятора, стандарт языка, тип сборки и разрядность платформы. Всё определяется на этапе компиляции через предопределённые макросы:

|Что выводится|Источник|
|:---|:---|
|Компилятор и версия|`__clang__` (`__clang_major__`…), `__GNUC__` (`__GNUC_MINOR__`…), `_MSC_VER` / `_MSC_FULL_VER`|
|Стандарт языка|`__cplusplus`|
|Тип сборки|`NDEBUG` (определён — Release, нет — Debug)|
|Разрядность|`sizeof(void*)` (8 байт — 64 бита, 4 байта — 32 бита)|

Порядок проверки важен: `__clang__` проверяется первым, потому что Clang тоже определяет `__GNUC__`, а clang-cl — ещё и `_MSC_VER`.

`src/main.cpp`:

```cpp
#include <iostream>
#include <string>

namespace
{

// Имя и версия компилятора.
// __clang__ проверяется первым: clang тоже определяет __GNUC__ (а clang-cl -- _MSC_VER).
std::string CompilerInfo()
{
#if defined(__clang__)
    return "Clang " + std::to_string(__clang_major__) + "." +
           std::to_string(__clang_minor__) + "." + std::to_string(__clang_patchlevel__);
#elif defined(__GNUC__)
    return "GCC " + std::to_string(__GNUC__) + "." +
           std::to_string(__GNUC_MINOR__) + "." + std::to_string(__GNUC_PATCHLEVEL__);
#elif defined(_MSC_VER)
    // _MSC_VER = 1944 -> 19.44, _MSC_FULL_VER = 194435230 -> сборка 35230
    return "MSVC " + std::to_string(_MSC_VER / 100) + "." +
           std::to_string(_MSC_VER % 100) + "." + std::to_string(_MSC_FULL_VER % 100000) +
           " (_MSC_VER=" + std::to_string(_MSC_VER) + ")";
#else
    return "unknown compiler";
#endif
}

// Стандарт языка по значению __cplusplus.
// В MSVC без флага /Zc:__cplusplus макрос всегда равен 199711L.
std::string StandardInfo()
{
    const long value = __cplusplus;
    std::string name;
    if (value > 202002L)
        name = "C++23 or newer";
    else if (value == 202002L)
        name = "C++20";
    else if (value == 201703L)
        name = "C++17";
    else if (value == 201402L)
        name = "C++14";
    else if (value == 201103L)
        name = "C++11";
    else
        name = "C++98/03";
    return name + " (__cplusplus=" + std::to_string(value) + ")";
}

// Тип сборки: в Release CMake определяет макрос NDEBUG.
const char* BuildTypeInfo()
{
#ifdef NDEBUG
    return "Release";
#else
    return "Debug";
#endif
}

} // namespace

int main()
{
    std::cout << "EnvironmentTest OK" << std::endl;
    std::cout << "Compiler:  " << CompilerInfo() << std::endl;
    std::cout << "Standard:  " << StandardInfo() << std::endl;
    std::cout << "Build:     " << BuildTypeInfo() << std::endl;
    std::cout << "Platform:  " << sizeof(void*) * 8 << "-bit (sizeof(void*)="
              << sizeof(void*) << ")" << std::endl;

    return 0;
}
```

Флаг `/Zc:__cplusplus` подключается в `CMakeLists.txt` только для MSVC (`if(MSVC)`). Без него MSVC ради совместимости со старым кодом всегда сообщает `__cplusplus = 199711L` независимо от реального стандарта. Флаг `/utf-8` нужен, чтобы компилятор читал исходник (комментарии на русском) как UTF-8.

Вывод до задания стандарта в `CMakeLists.txt` (MSVC по умолчанию использует C++14):

```
EnvironmentTest OK
Compiler:  MSVC 19.44.35230 (_MSC_VER=1944)
Standard:  C++14 (__cplusplus=201402)
Build:     Debug
Platform:  64-bit (sizeof(void*)=8)
```

### Задание 2. Стандарт C++17 в CMakeLists.txt

```cmake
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
```

- `CMAKE_CXX_STANDARD 17` — CMake передаёт компилятору флаг стандарта (для MSVC — `/std:c++17`).
- `CMAKE_CXX_STANDARD_REQUIRED ON` — если компилятор не поддерживает C++17, конфигурация завершится ошибкой, а не откатится на старый стандарт.
- `CMAKE_CXX_EXTENSIONS OFF` — без нестандартных расширений (для GCC/Clang `-std=c++17` вместо `-std=gnu++17`).

После изменения вывод стал `Standard:  C++17 (__cplusplus=201703)` вместо `C++14 (__cplusplus=201402)`.

### Задание 3. Сборка в конфигурациях Debug и Release

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\EnvironmentTest.exe
cmake --build build --config Release
.\build\Release\EnvironmentTest.exe
```

Вывод Debug-версии (`build\Debug\EnvironmentTest.exe`):

```
EnvironmentTest OK
Compiler:  MSVC 19.44.35230 (_MSC_VER=1944)
Standard:  C++17 (__cplusplus=201703)
Build:     Debug
Platform:  64-bit (sizeof(void*)=8)
```

Вывод Release-версии (`build\Release\EnvironmentTest.exe`):

```
EnvironmentTest OK
Compiler:  MSVC 19.44.35230 (_MSC_VER=1944)
Standard:  C++17 (__cplusplus=201703)
Build:     Release
Platform:  64-bit (sizeof(void*)=8)
```

Версии различаются только строкой `Build`: в конфигурации Release CMake добавляет к флагам компиляции `/DNDEBUG` (вместе с оптимизацией `/O2`), в Debug этот макрос не определён.
