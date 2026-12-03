# Лабораторная работа №2. BasicUT

Ташкинов Роман Александрович, группа 1ИВТ2

Вариант 1 (конвертер массы)

Репозиторий: https://github.com/WwShaDoWwW/aip

## Общая часть

### 1. Сборка и запуск

```
cmake -S . -B build
cmake --build build
```

```
  BasicUT.vcxproj -> C:\Users\1\aip\BasicUT\build\Debug\BasicUT.exe
  BasicUTRunner.vcxproj -> C:\Users\1\aip\BasicUT\build\Debug\BasicUTRunner.exe
```

Приложение (до изменений):

```
> .\build\Debug\BasicUT.exe --in 1500 --ct 0
1500 MillimeterToMeter equals 1.5
> .\build\Debug\BasicUT.exe --in 250 --ct 1
250 CentimeterToMeter equals 2.5
> .\build\Debug\BasicUT.exe
Usage: --in <input> --ct <conversion_type>
Conversion types: 0=MillimeterToMeter, 1=CentimeterToMeter, 2=DecimeterToMeter, 3=MeterToKilometer
```

Раннер (до изменений):

```
Running 2 tests...
[PASS] Test 1
[PASS] Test 2
Results: 2 passed, 0 failed
```

### 2. Тесты на все типы конвертации

Добавил функцию сравнения с допуском и тесты на каждый тип + тест на 0:

```cpp
bool IsEqual(double a, double b, double eps = 1e-9)
{
    return std::fabs(a - b) < eps;
}

int TestMillimeterToMeter()
{
    double result = NConverter::Convert(1500., NConverter::EConversionType::MillimeterToMeter);
    return IsEqual(result, 1.5) ? 0 : 1;
}

int TestCentimeterToMeter()
{
    double result = NConverter::Convert(250., NConverter::EConversionType::CentimeterToMeter);
    return IsEqual(result, 2.5) ? 0 : 1;
}

int TestDecimeterToMeter()
{
    double result = NConverter::Convert(35., NConverter::EConversionType::DecimeterToMeter);
    return IsEqual(result, 3.5) ? 0 : 1;
}

int TestMeterToKilometer()
{
    double result = NConverter::Convert(4200., NConverter::EConversionType::MeterToKilometer);
    return IsEqual(result, 4.2) ? 0 : 1;
}

int TestZeroInput()
{
    if (!IsEqual(NConverter::Convert(0., NConverter::EConversionType::MillimeterToMeter), 0.))
        return 1;
    if (!IsEqual(NConverter::Convert(0., NConverter::EConversionType::CentimeterToMeter), 0.))
        return 2;
    if (!IsEqual(NConverter::Convert(0., NConverter::EConversionType::DecimeterToMeter), 0.))
        return 3;
    if (!IsEqual(NConverter::Convert(0., NConverter::EConversionType::MeterToKilometer), 0.))
        return 4;
    return 0;
}
```

В TestZeroInput разные коды возврата, чтобы было видно на каком типе упало.

### 3. Имя теста в CFixture

AddTest теперь принимает имя, имена хранятся в отдельном векторе и выводятся вместо номера:

```cpp
void AddTest(const std::string& name, std::function<int()> test)
{
    m_names.push_back(name);
    m_tests.emplace_back(std::move(test));
}
```

```cpp
std::cout << "[FAIL] " << m_names[i] << ": " << result << std::endl;
```

### 4. Код возврата раннера

Добавил в CFixture метод Failed(), main возвращает 1 если есть упавшие тесты:

```cpp
int Failed() const
{
    return m_failed;
}
```

```cpp
    f.Run();

    return f.Failed() > 0 ? 1 : 0;
```

### 5. CTest

В CMakeLists.txt добавил:

```cmake
add_test(NAME BasicUTRunner COMMAND BasicUTRunner)
```

```
> cd build
> ctest -C Debug --output-on-failure
Test project C:/Users/1/aip/BasicUT/build
    Start 1: BasicUTRunner
1/1 Test #1: BasicUTRunner ....................   Passed    0.02 sec

100% tests passed out of 1

Total Test time (real) =   0.06 sec
```

## Вариант 1. Конвертер массы

### MassConverter.h / MassConverter.cpp

```cpp
// модуль варианта 1 - конвертер массы (объявления)
#pragma once

namespace NMassConverter
{

// 5 типов перевода массы из задания
enum class EMassConversionType
{
    MilligramToGram,
    GramToKilogram,
    KilogramToTon,
    TonToKilogram,
    PoundToKilogram,
    UnsupportedConversion = 999
};

// сама функция написана в MassConverter.cpp
double Convert(double in, EMassConversionType ct);

}
```

```cpp
#include <stdexcept>

#include "MassConverter.h"

namespace NMassConverter
{

// перевод единиц массы
double Convert(double in, EMassConversionType ct)
{
    // отрицательная масса - ошибка std::invalid_argument
    if (in < 0)
        throw std::invalid_argument("Input value must not be negative");

    // для каждого типа своя формула
    switch (ct)
    {
        case EMassConversionType::MilligramToGram:
            return in / 1000;
        case EMassConversionType::GramToKilogram:
            return in / 1000;
        case EMassConversionType::KilogramToTon:
            return in / 1000;
        case EMassConversionType::TonToKilogram:
            return in * 1000;
        // 1 фунт = 0.45359237 кг
        case EMassConversionType::PoundToKilogram:
            return in * 0.45359237;
        // неподдерживаемый тип - ошибка
        default:
            throw std::invalid_argument("Invalid conversion type");
    }
}
}
```

### Сборка

MassConverter.cpp добавил в обе цели:

```cmake
set(BasicUT_SRCS
    src/main.cpp
    src/Converter.cpp
    src/Converter.h
    src/MassConverter.cpp
    src/MassConverter.h
)
...
set(BasicUT_TESTS_SRCS
    tests/testMain.cpp
    src/Converter.cpp
    src/MassConverter.cpp
)
```

### Консольное приложение

Добавил аргумент `--mode length|mass` (по умолчанию length). Для mass типы 0..4. Ошибки из Convert теперь ловятся и выводятся, код возврата 1.

```
> BasicUT.exe --in 1500 --ct 0
1500 MillimeterToMeter equals 1.5
> BasicUT.exe --in 3 --ct 3
3 MeterToKilometer equals 0.003
> BasicUT.exe --mode mass --in 2500 --ct 0
2500 MilligramToGram equals 2.5
> BasicUT.exe --mode mass --in 750 --ct 1
750 GramToKilogram equals 0.75
> BasicUT.exe --mode mass --in 1200 --ct 2
1200 KilogramToTon equals 1.2
> BasicUT.exe --mode mass --in 3.5 --ct 3
3.5 TonToKilogram equals 3500
> BasicUT.exe --mode mass --in 10 --ct 4
10 PoundToKilogram equals 4.53592
> BasicUT.exe --mode mass --in -5 --ct 1
Error: Input value must not be negative
> BasicUT.exe --mode mass --in 5 --ct 7
Error: Invalid conversion type '7'. Must be from 0 to 4.
> BasicUT.exe --mode volume --in 5 --ct 1
Error: Unknown mode 'volume'. Must be length or mass.
> BasicUT.exe
Usage: [--mode length|mass] --in <input> --ct <conversion_type>
length (default): 0=MillimeterToMeter, 1=CentimeterToMeter, 2=DecimeterToMeter, 3=MeterToKilometer
mass: 0=MilligramToGram, 1=GramToKilogram, 2=KilogramToTon, 3=TonToKilogram, 4=PoundToKilogram
```

### Тесты

8 тестов на MassConverter: по одному на каждый тип, отрицательный ввод, неподдерживаемый тип, ноль.

```cpp
int TestMilligramToGram()
{
    double result = NMassConverter::Convert(2500., NMassConverter::EMassConversionType::MilligramToGram);
    return IsEqual(result, 2.5) ? 0 : 1;
}

int TestGramToKilogram()
{
    double result = NMassConverter::Convert(750., NMassConverter::EMassConversionType::GramToKilogram);
    return IsEqual(result, 0.75) ? 0 : 1;
}

int TestKilogramToTon()
{
    double result = NMassConverter::Convert(1200., NMassConverter::EMassConversionType::KilogramToTon);
    return IsEqual(result, 1.2) ? 0 : 1;
}

int TestTonToKilogram()
{
    double result = NMassConverter::Convert(3.5, NMassConverter::EMassConversionType::TonToKilogram);
    return IsEqual(result, 3500.) ? 0 : 1;
}

int TestPoundToKilogram()
{
    double result = NMassConverter::Convert(10., NMassConverter::EMassConversionType::PoundToKilogram);
    return IsEqual(result, 4.5359237) ? 0 : 1;
}

int TestMassNegativeInput()
{
    try
    {
        NMassConverter::Convert(-5., NMassConverter::EMassConversionType::GramToKilogram);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }

    return 1;
}

int TestMassUnsupportedConversionType()
{
    try
    {
        NMassConverter::Convert(1., NMassConverter::EMassConversionType::UnsupportedConversion);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }

    return 1;
}

int TestMassZeroInput()
{
    if (!IsEqual(NMassConverter::Convert(0., NMassConverter::EMassConversionType::MilligramToGram), 0.))
        return 1;
    if (!IsEqual(NMassConverter::Convert(0., NMassConverter::EMassConversionType::GramToKilogram), 0.))
        return 2;
    if (!IsEqual(NMassConverter::Convert(0., NMassConverter::EMassConversionType::KilogramToTon), 0.))
        return 3;
    if (!IsEqual(NMassConverter::Convert(0., NMassConverter::EMassConversionType::TonToKilogram), 0.))
        return 4;
    if (!IsEqual(NMassConverter::Convert(0., NMassConverter::EMassConversionType::PoundToKilogram), 0.))
        return 5;
    return 0;
}
```

Вывод раннера:

```
Running 15 tests...
[PASS] TestNegativeInput
[PASS] TestUnsupportedConversionType
[PASS] TestMillimeterToMeter
[PASS] TestCentimeterToMeter
[PASS] TestDecimeterToMeter
[PASS] TestMeterToKilometer
[PASS] TestZeroInput
[PASS] TestMilligramToGram
[PASS] TestGramToKilogram
[PASS] TestKilogramToTon
[PASS] TestTonToKilogram
[PASS] TestPoundToKilogram
[PASS] TestMassNegativeInput
[PASS] TestMassUnsupportedConversionType
[PASS] TestMassZeroInput
Results: 15 passed, 0 failed
```

## Пример провала теста

Специально поменял коэффициент для фунтов на неточный `0.4536`:

```cpp
        case EMassConversionType::PoundToKilogram:
            return in * 0.4536;
```

Раннер:

```
Running 15 tests...
[PASS] TestNegativeInput
[PASS] TestUnsupportedConversionType
[PASS] TestMillimeterToMeter
[PASS] TestCentimeterToMeter
[PASS] TestDecimeterToMeter
[PASS] TestMeterToKilometer
[PASS] TestZeroInput
[PASS] TestMilligramToGram
[PASS] TestGramToKilogram
[PASS] TestKilogramToTon
[PASS] TestTonToKilogram
[FAIL] TestPoundToKilogram: 1
[PASS] TestMassNegativeInput
[PASS] TestMassUnsupportedConversionType
[PASS] TestMassZeroInput
Results: 14 passed, 1 failed
```

Код возврата 1, ctest тоже показывает ошибку:

```
1/1 Test #1: BasicUTRunner ....................***Failed    0.02 sec
...
0% tests passed, 1 tests failed out of 1

The following tests FAILED:
	  1 - BasicUTRunner (Failed)
Errors while running CTest
```

Вернул 0.45359237, все 15 тестов снова проходят.

## Скриншоты вывода

Приложение:

![Вывод BasicUT](./images/app.png "BasicUT")

Тесты и ctest:

![Вывод BasicUTRunner и ctest](./images/tests.png "Тесты")

## Контрольные вопросы

**1. Почему логика вынесена в Converter.cpp, а не в main.cpp?**
Потому что в main.cpp своя функция main, и её нельзя подключить к раннеру (у раннера тоже есть main, будет две). А Converter.cpp можно собрать и в приложение, и в тесты.

**2. Почему Converter.cpp в двух целях? Как избежать двойной компиляции?**
Он нужен и приложению, и раннеру, каждая цель компилирует его отдельно. Можно сделать из него библиотеку через add_library и подключить к обеим целям через target_link_libraries, тогда он соберется один раз:

```cmake
add_library(Converters STATIC src/Converter.cpp src/MassConverter.cpp)
target_link_libraries(BasicUT Converters)
target_link_libraries(BasicUTRunner Converters)
```

**3. Почему double нельзя сравнивать через ==?**
Дробные числа хранятся в двоичном виде с погрешностью, например 0.1 + 0.2 не равно точно 0.3. Поэтому сравнивают разницу с маленьким eps.

**4. Зачем раннеру ненулевой код при провале?**
Чтобы ctest и CI понимали что тесты упали. Они смотрят на код возврата, а не на текст вывода. Без этого ctest показывал бы Passed даже если тест упал.

**5. Чем модульный тест отличается от ручной проверки?**
Тест проверяет одну функцию автоматически и каждый раз одинаково, его можно запускать после любого изменения. Руками надо каждый раз вводить значения и смотреть глазами, легко что-то пропустить.
