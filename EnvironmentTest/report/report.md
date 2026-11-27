# Отчёт по лабораторной работе №1 «EnvironmentTest — настройка окружения»

| Поле | Значение |
|:---|:---|
| ФИО студента | Ташкинов Роман Александрович |
| Группа | 1ИВТ2 |
| Номер работы | 1 (EnvironmentTest) |
| Вариант | _указать_ |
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

## Вариант _N_

_Заполняется после выполнения варианта._
