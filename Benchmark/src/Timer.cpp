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
