#pragma once

namespace NMassConverter
{

enum class EMassConversionType
{
    MilligramToGram,
    GramToKilogram,
    KilogramToTon,
    TonToKilogram,
    PoundToKilogram,
    UnsupportedConversion = 999
};

double Convert(double in, EMassConversionType ct);

}
