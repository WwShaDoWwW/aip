#include <iostream>
#include <vector>
#include <functional>
#include <string>
#include <cmath>

#include "../src/Converter.h"
#include "../src/MassConverter.h"

// этот интерфейс и класс ниже были в исходном шаблоне, на тесты не влияют
class ISomeInterface
{
    public:
        ~ISomeInterface() = default;
        virtual void Method() = 0;
};

class CInterface : public ISomeInterface
{
    public:
        CInterface() = default;

        void Method() override
        {
             // OK
        };
};

// CFixture - наш маленький фреймворк: хранит тесты, запускает и считает результат
class CFixture
{
public:
    // добавить тест: имя и функция
    void AddTest(const std::string& name, std::function<int()> test)
    {
        m_names.push_back(name);
        m_tests.emplace_back(std::move(test));
    }

    // запуск всех тестов по очереди
    void Run()
    {
        std::cout << "Running " << m_tests.size() << " tests..." << std::endl;

        for (size_t i = 0; i < m_tests.size(); ++i)
        {
            try
            {
                // тест вернул 0 - прошел, не 0 - провален
                const auto result = m_tests[i]();
                if (result == 0)
                {
                    m_passed++;
                    std::cout << "[PASS] " << m_names[i] << std::endl;
                }
                else
                {
                    m_failed++;
                    std::cout << "[FAIL] " << m_names[i] << ": " << result << std::endl;
                }
            }
            // если из теста вылетело исключение - это тоже провал
            catch (const std::exception& e)
            {
                m_failed++;
                std::cout << "[FAIL] " << m_names[i] << ": " << e.what() << std::endl;
            }
        }

        std::cout << "Results: " << m_passed << " passed, " << m_failed << " failed\n";
    }

    // сколько тестов упало
    int Failed() const
    {
        return m_failed;
    }

private:
    std::vector<std::string> m_names;
    std::vector<std::function<int()>> m_tests;
    int m_passed = 0;
    int m_failed = 0;
};

// double нельзя сравнивать через ==, поэтому проверяем разницу с допуском eps
bool IsEqual(double a, double b, double eps = 1e-9)
{
    return std::fabs(a - b) < eps;
}

// ---- Converter ----

// тест: на отрицательное число должно быть исключение
int TestNegativeInput()
{
    try
    {
        NConverter::Convert(-1.0, NConverter::EConversionType::MillimeterToMeter);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }

    return 1;
}

// тест: на неизвестный тип должно быть исключение
int TestUnsupportedConversionType()
{
    try
    {
        NConverter::Convert(12., NConverter::EConversionType::UnsupportedConversion);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }

    return 1;
}

// тесты перевода: вызвали функцию и сравнили с правильным ответом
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

// тест на 0, разные коды 1..4 показывают, на каком типе ошибка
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

// ---- MassConverter ----

// тесты для массы (вариант 1) устроены так же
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

// регистрируем все тесты и запускаем
int main()
{
    CInterface i;
    CFixture f;

    f.AddTest("TestNegativeInput", TestNegativeInput);
    f.AddTest("TestUnsupportedConversionType", TestUnsupportedConversionType);
    f.AddTest("TestMillimeterToMeter", TestMillimeterToMeter);
    f.AddTest("TestCentimeterToMeter", TestCentimeterToMeter);
    f.AddTest("TestDecimeterToMeter", TestDecimeterToMeter);
    f.AddTest("TestMeterToKilometer", TestMeterToKilometer);
    f.AddTest("TestZeroInput", TestZeroInput);

    f.AddTest("TestMilligramToGram", TestMilligramToGram);
    f.AddTest("TestGramToKilogram", TestGramToKilogram);
    f.AddTest("TestKilogramToTon", TestKilogramToTon);
    f.AddTest("TestTonToKilogram", TestTonToKilogram);
    f.AddTest("TestPoundToKilogram", TestPoundToKilogram);
    f.AddTest("TestMassNegativeInput", TestMassNegativeInput);
    f.AddTest("TestMassUnsupportedConversionType", TestMassUnsupportedConversionType);
    f.AddTest("TestMassZeroInput", TestMassZeroInput);

    f.Run();

    // код 1 если что-то упало - по нему ctest понимает результат
    return f.Failed() > 0 ? 1 : 0;
}
