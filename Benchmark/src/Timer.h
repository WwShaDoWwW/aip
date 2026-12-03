#pragma once

#include <chrono>
#include <string>

namespace NBenchmark
{

// таймер: засекает время в конструкторе, печатает в деструкторе (RAII)
class CTimer
{
    public:
        explicit CTimer(const std::string& label);

        ~CTimer();

    private:
        std::string m_label;
        // steady_clock не зависит от перевода системных часов
        std::chrono::steady_clock::time_point m_startTime;
};

} // namespace NBenchmark
