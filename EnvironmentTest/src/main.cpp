#include <iostream>
#include <string>

namespace
{

// Имя и версия компилятора.
// __clang__ проверяется первым: clang тоже определяет __GNUC__ (а clang-cl -- _MSC_VER).
std::string CompilerInfo()
{
#if defined(__clang__)
    return "Clang " + std::to_string(__clang_major__) + "." +
           std::to_string(__clang_minor__) + "." + std::to_string(__clang_patchlevel__);
#elif defined(__GNUC__)
    return "GCC " + std::to_string(__GNUC__) + "." +
           std::to_string(__GNUC_MINOR__) + "." + std::to_string(__GNUC_PATCHLEVEL__);
#elif defined(_MSC_VER)
    // _MSC_VER = 1944 -> 19.44, _MSC_FULL_VER = 194435230 -> сборка 35230
    return "MSVC " + std::to_string(_MSC_VER / 100) + "." +
           std::to_string(_MSC_VER % 100) + "." + std::to_string(_MSC_FULL_VER % 100000) +
           " (_MSC_VER=" + std::to_string(_MSC_VER) + ")";
#else
    return "unknown compiler";
#endif
}

// Стандарт языка по значению __cplusplus.
// В MSVC без флага /Zc:__cplusplus макрос всегда равен 199711L.
std::string StandardInfo()
{
    const long value = __cplusplus;
    std::string name;
    if (value > 202002L)
        name = "C++23 or newer";
    else if (value == 202002L)
        name = "C++20";
    else if (value == 201703L)
        name = "C++17";
    else if (value == 201402L)
        name = "C++14";
    else if (value == 201103L)
        name = "C++11";
    else
        name = "C++98/03";
    return name + " (__cplusplus=" + std::to_string(value) + ")";
}

// Тип сборки: в Release CMake определяет макрос NDEBUG.
const char* BuildTypeInfo()
{
#ifdef NDEBUG
    return "Release";
#else
    return "Debug";
#endif
}

} // namespace

int main()
{
    std::cout << "EnvironmentTest OK" << std::endl;
    std::cout << "Compiler:  " << CompilerInfo() << std::endl;
    std::cout << "Standard:  " << StandardInfo() << std::endl;
    std::cout << "Build:     " << BuildTypeInfo() << std::endl;
    std::cout << "Platform:  " << sizeof(void*) * 8 << "-bit (sizeof(void*)="
              << sizeof(void*) << ")" << std::endl;

    return 0;
}
