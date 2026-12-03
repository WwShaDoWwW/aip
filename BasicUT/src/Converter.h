// заголовочный файл: тут только объявления. #pragma once - не подключать дважды
#pragma once

// namespace - "папка" для имен, чтобы они не пересекались
namespace NConverter
{

// список возможных типов конвертации длины
enum class EConversionType
{
    MillimeterToMeter, 
    CentimeterToMeter,
    DecimeterToMeter,
    MeterToKilometer,
    UnsupportedConversion = 999
};


// объявление функции: что переводим и каким способом
double Convert(double in, EConversionType ct);

}