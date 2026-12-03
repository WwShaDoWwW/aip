// iostream - стандартная библиотека C++ для вывода в консоль (std::cout)
#include <iostream>

// main - с этой функции начинается программа
int main()
{
    // std::cout - вывод на экран, std::endl - перевод строки
    std::cout << "EnvironmentTest OK" << std::endl;

    // компилятор
// #if выполняется ДО компиляции: в exe попадает только одна ветка.
// каждый компилятор сам объявляет свой макрос (__clang__, __GNUC__, _MSC_VER)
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
    // __cplusplus - номер стандарта: 201703 значит C++17
    std::cout << "C++ standard: " << __cplusplus << std::endl;

    // тип сборки
// макрос NDEBUG есть только в сборке Release
#ifdef NDEBUG
    std::cout << "Build: Release" << std::endl;
#else
    std::cout << "Build: Debug" << std::endl;
#endif

    // sizeof(void*) - размер указателя в байтах, * 8 - переводим в биты
    std::cout << "Platform: " << sizeof(void*) * 8 << " bit" << std::endl;

    // 0 - программа завершилась без ошибок
    return 0;
}
