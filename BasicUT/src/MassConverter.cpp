#include <stdexcept>

#include "MassConverter.h"

namespace NMassConverter
{

double Convert(double in, EMassConversionType ct)
{
    if (in < 0)
        throw std::invalid_argument("Input value must not be negative");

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
        case EMassConversionType::PoundToKilogram:
            return in * 0.45359237;
        default:
            throw std::invalid_argument("Invalid conversion type");
    }
}
}
