#include <iostream>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <random>
#include <string>
#include <vector>

#include "../src/Timer.h"
#include "../src/Sorting.h"

// генераторы случайных данных
std::vector<int> GenerateIntVector(size_t size, int minVal, int maxVal)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(minVal, maxVal);

    std::vector<int> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<double> GenerateDoubleVector(size_t size, double minVal, double maxVal)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dist(minVal, maxVal);

    std::vector<double> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<std::string> GenerateStringVector(size_t size, int minStringSize, int maxStringSize)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> len_dist(minStringSize, maxStringSize);
    std::uniform_int_distribution<> char_dist(97, 122);

    std::vector<std::string> result(size);
    for (auto& str : result)
    {
        size_t len = len_dist(gen);
        str.resize(len);
        for (auto& c : str)
        {
            c = char_dist(gen);
        }
    }

    return result;
}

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

// один тест: имя и функция (0 - успех)
class CTestCase
{
public:
    explicit CTestCase(const std::string& name, std::function<int()> test) :
        m_name(name),
        m_test(std::move(test))
    {
    }

    const std::string& GetName() const
    {
        return m_name;
    }

    int operator()() const
    {
        return m_test();
    }

private:
    const std::string m_name;
    const std::function<int()> m_test;
};


// запускает все тесты и считает результат
class CFixture
{
public:
    void AddTest(const CTestCase& test)
    {
        m_tests.emplace_back(std::move(test));
    }

    int Failed() const
    {
        return m_failed;
    }

    void Run()
    {
        std::cout << "Running " << m_tests.size() << " tests..." << std::endl;

        for (const auto& test : m_tests)
        {
            try
            {
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Test " << test.GetName() << std::endl;
                std::cout << "--------------------------------" << std::endl;
                const auto result = test();
                if (result == 0)
                {
                    m_passed++;
                    std::cout << "[PASS] Test " << test.GetName() << std::endl;
                }
                else
                {
                    m_failed++;
                    std::cout << "[FAIL] Test " << test.GetName() << ": " << result << std::endl;
                }
            }
            catch (const std::exception& e)
            {
                m_failed++;
                std::cout << "[FAIL] Test " << test.GetName() << ": " << e.what() << std::endl;
            }
        }

        std::cout << "Results: " << m_passed << " passed, " << m_failed << " failed\n";
    }

private:
    std::vector<CTestCase> m_tests;
    int m_passed = 0;
    int m_failed = 0;
};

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
