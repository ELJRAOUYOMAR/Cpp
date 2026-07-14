#include <iostream>
#include "Array.hpp"

int main()
{
    // default-initialized values must be 0, not garbage
    Array<int> a(5);
    for (unsigned int i = 0; i < a.size(); i++)
        std::cout << a[i] << " ";
    std::cout << std::endl;

    // copy is independent from the original
    a[0] = 42;
    Array<int> b(a);
    a[0] = 100;
    std::cout << "a[0]=" << a[0] << " b[0]=" << b[0] << std::endl;

    // out-of-bounds access throws
    try {
        std::cout << a[10] << std::endl;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}