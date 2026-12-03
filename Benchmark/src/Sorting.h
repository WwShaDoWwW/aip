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
