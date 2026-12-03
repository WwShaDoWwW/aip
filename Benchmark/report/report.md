# Лабораторная работа №3. Benchmark

Ташкинов Роман Александрович, группа 1ИВТ2

Вариант 1 (квадратичные сортировки и характер входных данных)

Репозиторий: https://github.com/WwShaDoWwW/aip

Коммит с кодом: https://github.com/WwShaDoWwW/aip/commit/4a0f0cf

## Компьютер

|Что|Значение|
|:---|:---|
|Процессор|Intel Core 5 210H|
|Память|16 ГБ (доступно 15.6)|
|ОС|Windows 11 Pro|
|Компилятор|MSVC 19.44 (Build Tools 2022)|

Все времена в микросекундах.

## Общая часть

### 1. Исходный проект в Debug и Release

```
cmake -S . -B build
cmake --build build --config Debug
cmake --build build --config Release
```

Debug:

```
Running 3 tests...
--------------------------------
Test Test1 (size: 1000, minVal: 0, maxVal: 1000)
--------------------------------
Duration: 7311 microseconds
Duration: 139 microseconds
[PASS] Test Test1 (size: 1000, minVal: 0, maxVal: 1000)
--------------------------------
Test Test2 (size: 5000, minVal: 0, maxVal: 1000)
--------------------------------
Duration: 190025 microseconds
Duration: 770 microseconds
[PASS] Test Test2 (size: 5000, minVal: 0, maxVal: 1000)
--------------------------------
Test Test3 (size: 100, minVal: 10'000'000, maxVal: 100'000'000)
--------------------------------
Duration: 79 microseconds
Duration: 9 microseconds
[PASS] Test Test3 (size: 100, minVal: 10'000'000, maxVal: 100'000'000)
Results: 3 passed, 0 failed
```

Release:

```
Running 3 tests...
--------------------------------
Test Test1 (size: 1000, minVal: 0, maxVal: 1000)
--------------------------------
Duration: 555 microseconds
Duration: 32 microseconds
[PASS] Test Test1 (size: 1000, minVal: 0, maxVal: 1000)
--------------------------------
Test Test2 (size: 5000, minVal: 0, maxVal: 1000)
--------------------------------
Duration: 15819 microseconds
Duration: 183 microseconds
[PASS] Test Test2 (size: 5000, minVal: 0, maxVal: 1000)
--------------------------------
Test Test3 (size: 100, minVal: 10'000'000, maxVal: 100'000'000)
--------------------------------
Duration: 10 microseconds
Duration: 2 microseconds
[PASS] Test Test3 (size: 100, minVal: 10'000'000, maxVal: 100'000'000)
Results: 3 passed, 0 failed
```

В Debug пузырек медленнее больше чем в 10 раз, потому что нет оптимизаций и есть проверки.

### 2-6. Что изменил

- добавил тест TestSmallSizes: вектор из 0, 1 и 2 элементов для всех алгоритмов;
- после сортировок проверка std::is_sorted, при ошибке тест возвращает не 0;
- оба алгоритма сортируют копии одного вектора (CompareSorts);
- добавил тесты для double и std::string;
- CTimer теперь принимает метку и использует steady_clock.

```cpp
#include "Timer.h"

#include <iostream>

namespace NBenchmark
{

// старт замера
CTimer::CTimer(const std::string& label) : m_label(label)
{
    m_startTime = std::chrono::steady_clock::now();
}

// вызывается сам, когда таймер выходит из блока { }
CTimer::~CTimer()
{
    auto endTime = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - m_startTime).count();
    std::cout << m_label << ": " << duration << " microseconds" << std::endl;
}

} // namespace NBenchmark
```

### 7. Возврат кода и CTest

main раннера возвращает 1 если есть упавшие тесты. В CMakeLists.txt добавил `add_test(NAME BenchmarkUTRunner COMMAND BenchmarkUTRunner)`.

```
Test project C:/Users/1/aip/Benchmark/build
    Start 1: BenchmarkUTRunner
1/1 Test #1: BenchmarkUTRunner ................   Passed    3.45 sec

100% tests passed out of 1

Total Test time (real) =   3.48 sec
```

### 8. Коммит

Изменения закоммичены и отправлены в репозиторий.

## Вариант 1

### Алгоритмы (Sorting.h)

```cpp
// все сортировки в заголовке, потому что это шаблоны (работают с любым типом T)
#pragma once

#include <algorithm>
#include <utility>
#include <vector>

namespace NBenchmark
{

// счетчики сравнений и обменов. если передать nullptr - не считаем
struct SCounter
{
    long long comparisons = 0;
    long long swaps = 0;
};

// сравнение a > b с подсчетом
template<typename T>
bool Greater(const T& a, const T& b, SCounter* c)
{
    if (c)
        c->comparisons++;
    return a > b;
}

// обычный пузырек: всегда делает все проходы, O(n^2)
template<typename T>
void BubbleSortClassic(std::vector<T>& arr, SCounter* c = nullptr)
{
    const size_t n = arr.size();
    if (n < 2)
    {
        return; // у пустого вектора n - 1 переполнит size_t
    }

    for (size_t i = 0; i < n - 1; ++i)
    {
        for (size_t j = 0; j < n - 1; ++j)
        {
            if (Greater(arr[j], arr[j + 1], c))
            {
                std::swap(arr[j], arr[j + 1]);
                if (c)
                    c->swaps++;
            }
        }
    }
}

// улучшенный пузырек
template<typename T>
void BubbleSortOptimized(std::vector<T>& arr, SCounter* c = nullptr)
{
    const size_t n = arr.size();
    if (n < 2)
    {
        return;
    }

    for (size_t i = 0; i < n - 1; ++i)
    {
        bool swapped = false;
        // конец вектора уже отсортирован, поэтому - i
        for (size_t j = 0; j < n - 1 - i; ++j)
        {
            if (Greater(arr[j], arr[j + 1], c))
            {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
                if (c)
                    c->swaps++;
            }
        }
        // за проход ничего не поменяли - значит уже отсортировано
        if (!swapped)
            break;
    }
}

// вставками: берем элемент и двигаем большие вправо, пока не найдем ему место
// тут в swaps считаются сдвиги элементов
template<typename T>
void InsertionSort(std::vector<T>& arr, SCounter* c = nullptr)
{
    for (size_t i = 1; i < arr.size(); ++i)
    {
        T key = std::move(arr[i]);
        size_t j = i;
        while (j > 0 && Greater(arr[j - 1], key, c))
        {
            arr[j] = std::move(arr[j - 1]);
            --j;
            if (c)
                c->swaps++;
        }
        arr[j] = std::move(key);
    }
}

// выбором: ищем минимум в оставшейся части и ставим на место i
template<typename T>
void SelectionSort(std::vector<T>& arr, SCounter* c = nullptr)
{
    for (size_t i = 0; i + 1 < arr.size(); ++i)
    {
        size_t minIndex = i;
        for (size_t j = i + 1; j < arr.size(); ++j)
        {
            if (Greater(arr[minIndex], arr[j], c))
                minIndex = j;
        }
        if (minIndex != i)
        {
            std::swap(arr[i], arr[minIndex]);
            if (c)
                c->swaps++;
        }
    }
}

// стандартная сортировка, O(n log n). обмены внутри нее посчитать нельзя
template<typename T>
void StdSort(std::vector<T>& arr, SCounter* c = nullptr)
{
    if (c)
        std::sort(arr.begin(), arr.end(), [c](const T& a, const T& b) { c->comparisons++; return a < b; });
    else
        std::sort(arr.begin(), arr.end());
}

} // namespace NBenchmark
```

### Генераторы данных

```cpp
// отсортированный вектор
std::vector<int> GenerateSortedVector(size_t size)
{
    auto vec = GenerateIntVector(size, 0, 1000000);
    std::sort(vec.begin(), vec.end());
    return vec;
}

// отсортированный наоборот
std::vector<int> GenerateReversedVector(size_t size)
{
    auto vec = GenerateSortedVector(size);
    std::reverse(vec.begin(), vec.end());
    return vec;
}

// почти отсортированный: меняем местами 1% случайных пар
std::vector<int> GenerateNearlySortedVector(size_t size)
{
    auto vec = GenerateSortedVector(size);
    if (size < 2)
        return vec;

    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, size - 1);
    for (size_t i = 0; i < size / 100; ++i)
    {
        std::swap(vec[dist(gen)], vec[dist(gen)]);
    }
    return vec;
}
```

### Замеры

```cpp
using TVector = std::vector<int>;
using TSort = void (*)(TVector&, NBenchmark::SCounter*);

// все сравниваемые алгоритмы
const std::vector<std::pair<std::string, TSort>> ALGORITHMS = {
    {"Classic",   NBenchmark::BubbleSortClassic<int>},
    {"Optimized", NBenchmark::BubbleSortOptimized<int>},
    {"Insertion", NBenchmark::InsertionSort<int>},
    {"Selection", NBenchmark::SelectionSort<int>},
    {"std::sort", NBenchmark::StdSort<int>},
};

// пузырек и std::sort сортируют КОПИИ одного и того же вектора
template<typename T>
int CompareSorts(const std::vector<T>& source)
{
    auto first = source;
    {
        NBenchmark::CTimer timer("BubbleSortClassic");
        NBenchmark::BubbleSortClassic(first);
    }

    auto second = source;
    {
        NBenchmark::CTimer timer("StdSort");
        NBenchmark::StdSort(second);
    }

    // проверяем, что действительно отсортировано
    if (!std::is_sorted(first.begin(), first.end()))
        return 1;
    if (!std::is_sorted(second.begin(), second.end()))
        return 2;
    return 0;
}

int SortIntVector(size_t size, int minVal, int maxVal)
{
    return CompareSorts(GenerateIntVector(size, minVal, maxVal));
}

int Test1()
{
    return SortIntVector(1000, 0, 1000);
}

int Test2()
{
    return SortIntVector(5000, 0, 1000);
}

int Test3()
{
    return SortIntVector(100, 10'000'000, 100'000'000);
}

int TestDouble()
{
    return CompareSorts(GenerateDoubleVector(1000, -100.0, 100.0));
}

int TestString()
{
    return CompareSorts(GenerateStringVector(1000, 1, 10));
}

// граничные случаи: 0, 1 и 2 элемента, проверяем все алгоритмы
int TestSmallSizes()
{
    const std::vector<TVector> inputs = {{}, {5}, {2, 1}};
    for (const auto& input : inputs)
    {
        for (const auto& [name, sort] : ALGORITHMS)
        {
            auto vec = input;
            sort(vec, nullptr);
            if (!std::is_sorted(vec.begin(), vec.end()) || vec.size() != input.size())
                return 1;
        }
    }
    return 0;
}

TVector MakeData(const std::string& kind, size_t size)
{
    if (kind == "random")
        return GenerateIntVector(size, 0, 1000000);
    if (kind == "sorted")
        return GenerateSortedVector(size);
    if (kind == "reversed")
        return GenerateReversedVector(size);
    return GenerateNearlySortedVector(size);
}

const std::vector<std::string> KINDS = {"random", "sorted", "reversed", "nearly"};

void PrintHeader()
{
    std::cout << std::left << std::setw(10) << "data" << std::right << std::setw(6) << "size";
    for (const auto& [name, sort] : ALGORITHMS)
        std::cout << std::setw(12) << name;
    std::cout << std::endl;
}

// таблица времени (мкс), берем минимум из 5 повторов
int TableTime()
{
    PrintHeader();
    for (const auto& kind : KINDS)
    {
        for (size_t size : {1000, 2000, 4000, 8000})
        {
            const auto source = MakeData(kind, size);
            std::cout << std::left << std::setw(10) << kind << std::right << std::setw(6) << size;

            for (const auto& [name, sort] : ALGORITHMS)
            {
                long long best = -1;
                for (int repeat = 0; repeat < 5; ++repeat)
                {
                    auto vec = source; // копирование не входит в замер
                    const auto start = std::chrono::steady_clock::now();
                    sort(vec, nullptr);
                    const auto end = std::chrono::steady_clock::now();
                    const long long time = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

                    if (!std::is_sorted(vec.begin(), vec.end()))
                        return 1;
                    if (best < 0 || time < best)
                        best = time;
                }
                std::cout << std::setw(12) << best;
            }
            std::cout << std::endl;
        }
    }
    return 0;
}

// сколько сравнений и обменов на 8000 элементах
int TableCounters()
{
    std::cout << std::left << std::setw(10) << "data" << std::setw(12) << "algorithm"
              << std::right << std::setw(14) << "comparisons" << std::setw(12) << "swaps" << std::endl;
    for (const auto& kind : KINDS)
    {
        const auto source = MakeData(kind, 8000);
        for (const auto& [name, sort] : ALGORITHMS)
        {
            auto vec = source;
            NBenchmark::SCounter counter;
            sort(vec, &counter);
            if (!std::is_sorted(vec.begin(), vec.end()))
                return 1;

            std::cout << std::left << std::setw(10) << kind << std::setw(12) << name
                      << std::right << std::setw(14) << counter.comparisons;
            if (name == "std::sort")
                std::cout << std::setw(12) << "-" << std::endl;
            else
                std::cout << std::setw(12) << counter.swaps << std::endl;
        }
    }
    return 0;
}

int main()
{
    CFixture f;

    f.AddTest(CTestCase("Test1 (size: 1000, minVal: 0, maxVal: 1000)", Test1));
    f.AddTest(CTestCase("Test2 (size: 5000, minVal: 0, maxVal: 1000)", Test2));
    f.AddTest(CTestCase("Test3 (size: 100, minVal: 10'000'000, maxVal: 100'000'000)", Test3));
    f.AddTest(CTestCase("TestDouble (size: 1000)", TestDouble));
    f.AddTest(CTestCase("TestString (size: 1000)", TestString));
    f.AddTest(CTestCase("TestSmallSizes (0, 1, 2)", TestSmallSizes));
    f.AddTest(CTestCase("TableTime (microseconds, min of 5)", TableTime));
    f.AddTest(CTestCase("TableCounters (size: 8000)", TableCounters));

    f.Run();

    // не 0 - чтобы ctest видел провал
    return f.Failed() > 0 ? 1 : 0;
}
```

### Время (мкс, минимум из 5 повторов, Release)

|data|size|Classic|Optimized|Insertion|Selection|std::sort|
|:---|:---|:---|:---|:---|:---|:---|
|random|1000|583|471|121|764|11|
|random|2000|2173|1800|517|3082|52|
|random|4000|8740|6778|1896|12421|136|
|random|8000|34816|30248|7138|48388|295|
|sorted|1000|218|0|0|698|2|
|sorted|2000|862|0|1|2857|5|
|sorted|4000|3390|0|2|11736|13|
|sorted|8000|13915|1|6|50238|29|
|reversed|1000|689|553|238|744|4|
|reversed|2000|2727|2222|908|3085|8|
|reversed|4000|11152|8968|3668|12341|31|
|reversed|8000|45332|36263|14535|50506|39|
|nearly|1000|299|192|5|743|4|
|nearly|2000|1173|731|16|3112|8|
|nearly|4000|4201|2723|62|12507|17|
|nearly|8000|17836|11184|265|49933|35|

### Сравнения и обмены (8000 элементов)

У InsertionSort в колонке swaps посчитаны сдвиги. Обмены внутри std::sort посчитать нельзя.

|data|algorithm|comparisons|swaps|
|:---|:---|:---|:---|
|random|Classic|63984001|16041608|
|random|Optimized|31975497|16041608|
|random|Insertion|16049600|16041608|
|random|Selection|31996000|7989|
|random|std::sort|159140|-|
|sorted|Classic|63984001|0|
|sorted|Optimized|7999|0|
|sorted|Insertion|7999|0|
|sorted|Selection|31996000|0|
|sorted|std::sort|81278|-|
|reversed|Classic|63984001|31995974|
|reversed|Optimized|31996000|31995974|
|reversed|Insertion|31996000|31995974|
|reversed|Selection|31996000|4011|
|reversed|std::sort|100967|-|
|nearly|Classic|63984001|459358|
|nearly|Optimized|31530870|459358|
|nearly|Insertion|467355|459358|
|nearly|Selection|31996000|81|
|nearly|std::sort|84327|-|

## Скриншоты вывода

![Тесты](./images/tests.png "Тесты")

![Таблицы](./images/tables.png "Таблицы времени и счетчиков")

![CTest](./images/ctest.png "ctest")

## Выводы

- На случайных данных у квадратичных сортировок при увеличении размера в 2 раза время растет примерно в 4 раза (Classic: 8740 -> 34816), это O(n²). У std::sort растет чуть больше чем в 2 раза, это O(n log n).
- Нули в таблице значат что сортировка заняла меньше 1 мкс.
- **Почему InsertionSort и BubbleSortOptimized быстрые на почти отсортированных.** InsertionSort делает работу только там, где элемент стоит не на месте: сдвигов столько же, сколько неправильных пар (инверсий). На почти отсортированных их мало, поэтому сравнений в десятки раз меньше чем на случайных. На полностью отсортированных обе делают всего 7999 сравнений, то есть O(n).
- BubbleSortOptimized на почти отсортированных выигрывает заметно меньше InsertionSort: если хоть один маленький элемент стоит далеко в конце, он за проход сдвигается только на одну позицию, поэтому досрочный выход случается поздно. Сравнений у него почти столько же, сколько на случайных, а быстрее он из-за меньшего числа обменов.
- **Почему SelectionSort не ускоряется.** Он всегда ищет минимум во всей оставшейся части, поэтому сравнений всегда 31996000 при любых данных. Зато обменов у него мало (не больше n).
- Classic всегда делает 63984001 сравнение (7999 * 7999), разница во времени только из-за обменов.
- std::sort намного быстрее всех на случайных данных. На отсортированных InsertionSort и BubbleSortOptimized обгоняют его.

## Контрольные вопросы

**1. Почему замеры в Release?** В Debug выключены оптимизации и добавлены проверки, поэтому время в разы больше и растет непропорционально. В Release есть оптимизация /O2, встраивание функций, нет отладочных проверок.

**2. Как работает CTimer, что такое RAII?** В конструкторе запоминается время, в деструкторе считается разница и печатается. RAII - ресурс получают в конструкторе и освобождают в деструкторе. Примеры: std::vector, std::unique_ptr, std::lock_guard, std::ifstream.

**3. Почему мало одного замера?** Мешают другие программы, кэш, частота процессора. Берут минимум или медиану, потому что случайные задержки только увеличивают время и портят среднее.

**4. steady_clock, system_clock, high_resolution_clock?** steady_clock всегда идет только вперед. system_clock - системное время, его можно перевести. high_resolution_clock - самые точные часы, обычно это псевдоним одних из первых двух.

**5. Как отличить O(n), O(n log n), O(n²)?** При удвоении n время растет: примерно в 2 раза, чуть больше 2, примерно в 4 раза.

**6. Зачем проверка n < 2?** n имеет тип size_t без знака. Для пустого вектора n - 1 станет огромным числом и будет выход за границы массива.

**7. Почему функции в .h?** Это шаблоны, компилятору нужен весь код в том месте, где шаблон используется с конкретным типом.
