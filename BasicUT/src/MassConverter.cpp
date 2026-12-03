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
