#include "generator.hpp"
#include "identify.hpp"
#include <iostream>

int main()
{

    // generate 10 random objects and identify them
    for (int i = 0; i < 10; i++) {
        Base* obj = generate();

        std::cout << "Object: " << i + 1 << std::endl;
        std::cout << "Pointer version ";
        identify(obj);

        std::cout << "Reference version: ";
        identify(*obj);

        std::cout << std::endl;

        delete obj;
    }
    
    return 0;
}