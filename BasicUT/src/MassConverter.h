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
