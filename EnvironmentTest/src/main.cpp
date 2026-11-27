#include <iostream>

int main()
{
    std::cout << "EnvironmentTest OK" << std::endl;

    // компилятор
#if defined(__clang__)
    std::cout << "Compiler: Clang " << __clang_major__ << "." << __clang_minor__ << "." << __clang_patchlevel__ << std::endl;
#elif defined(__GNUC__)
    std::cout << "Compiler: GCC " << __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__ << std::endl;
#elif defined(_MSC_VER)
    std::cout << "Compiler: MSVC " << _MSC_VER << " (" << _MSC_FULL_VER << ")" << std::endl;
#else
    std::cout << "Compiler: unknown" << std::endl;
#endif

    // стандарт
    std::cout << "C++ standard: " << __cplusplus << std::endl;

    // тип сборки
#ifdef NDEBUG
    std::cout << "Build: Release" << std::endl;
#else
    std::cout << "Build: Debug" << std::endl;
#endif

    std::cout << "Platform: " << sizeof(void*) * 8 << " bit" << std::endl;

    return 0;
}
