#include <iostream>
#include <string>

#include "Converter.h"
#include "MassConverter.h"

// учим std::cout печатать название типа длины, а не число
std::ostream& operator<<(std::ostream& os, NConverter::EConversionType ct)
{
    switch (ct)
    {
        case NConverter::EConversionType::MillimeterToMeter:
            return os << "MillimeterToMeter";
        case NConverter::EConversionType::CentimeterToMeter:
            return os << "CentimeterToMeter";
        case NConverter::EConversionType::DecimeterToMeter:
            return os << "DecimeterToMeter";
        case NConverter::EConversionType::MeterToKilometer:
            return os << "MeterToKilometer";
        default:
            return os << "Unknown conversion type";
    }

}

// то же самое для типов массы
std::ostream& operator<<(std::ostream& os, NMassConverter::EMassConversionType ct)
{
    switch (ct)
    {
        case NMassConverter::EMassConversionType::MilligramToGram:
            return os << "MilligramToGram";
        case NMassConverter::EMassConversionType::GramToKilogram:
            return os << "GramToKilogram";
        case NMassConverter::EMassConversionType::KilogramToTon:
            return os << "KilogramToTon";
        case NMassConverter::EMassConversionType::TonToKilogram:
            return os << "TonToKilogram";
        case NMassConverter::EMassConversionType::PoundToKilogram:
            return os << "PoundToKilogram";
        default:
            return os << "Unknown conversion type";
    }
}

// подсказка, как запускать программу (std::cerr - вывод ошибок)
void PrintUsage()
{
    std::cerr << "Usage: [--mode length|mass] --in <input> --ct <conversion_type>" << std::endl;
    std::cerr << "length (default): 0=MillimeterToMeter, 1=CentimeterToMeter, 2=DecimeterToMeter, 3=MeterToKilometer" << std::endl;
    std::cerr << "mass: 0=MilligramToGram, 1=GramToKilogram, 2=KilogramToTon, 3=TonToKilogram, 4=PoundToKilogram" << std::endl;
}

// argc - количество аргументов, argv - сами аргументы из командной строки
int main(int argc, char* argv[])
{
    // argv[0] это имя программы, дальше пары "ключ значение":
    // 2 пары = 5 аргументов, 3 пары (с --mode) = 7
    if (argc != 5 && argc != 7)
    {
        PrintUsage();
        return 1;
    }

    // переменные, куда сложим то, что ввел пользователь
    double input_value = 0.0;
    int conversion_type = -1;
    std::string mode = "length";
    bool has_in = false;
    bool has_ct = false;

    // Parse command line arguments
    // идем по аргументам парами: ключ argv[i], значение argv[i + 1]
    for (int i = 1; i < argc; i += 2)
    {
        std::string arg = argv[i];
        std::string value = argv[i + 1];

        if (arg == "--in")
        {
            try
            {
                // stod - строка в дробное число, если там не число - будет исключение
                input_value = std::stod(value);
                has_in = true;
            }
            catch (const std::exception&)
            {
                std::cerr << "Error: Invalid input value '" << value << "'. Must be a number." << std::endl;
                return 1;
            }
        }
        else if (arg == "--ct")
        {
            try
            {
                // stoi - строка в целое число
                conversion_type = std::stoi(value);
                has_ct = true;
            }
            catch (const std::exception&)
            {
                std::cerr << "Error: Invalid conversion type '" << value << "'. Must be a number." << std::endl;
                return 1;
            }
        }
        else if (arg == "--mode")
        {
            if (value != "length" && value != "mass")
            {
                std::cerr << "Error: Unknown mode '" << value << "'. Must be length or mass." << std::endl;
                return 1;
            }
            mode = value;
        }
        else
        {
            std::cerr << "Error: Unknown argument '" << arg << "'" << std::endl;
            return 1;
        }
    }

    // проверяем, что оба обязательных аргумента переданы
    if (!has_in || !has_ct)
    {
        PrintUsage();
        return 1;
    }

    // у массы типы 0..4, у длины 0..3
    int max_ct = (mode == "mass") ? 4 : 3;
    if (conversion_type < 0 || conversion_type > max_ct)
    {
        std::cerr << "Error: Invalid conversion type '" << conversion_type << "'. Must be from 0 to " << max_ct << "." << std::endl;
        return 1;
    }

    // вызываем конвертер, ошибку от него ловим в catch
    try
    {
        if (mode == "mass")
        {
            // static_cast превращает число в тип из enum
            auto ct = static_cast<NMassConverter::EMassConversionType>(conversion_type);
            double result = NMassConverter::Convert(input_value, ct);
            std::cout << input_value << " " << ct << " equals " << result << std::endl;
        }
        else
        {
            auto ct = static_cast<NConverter::EConversionType>(conversion_type);
            double result = NConverter::Convert(input_value, ct);
            std::cout << input_value << " " << ct << " equals " << result << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
