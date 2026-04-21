#include "generator.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>


Base* generate(void) {
    static bool seeded = false;
    if (!seeded) {
        std::srand(std::time(NULL));
        seeded = true;
    }

    int choice = std::rand() % 3;

    std::cout << "Random = " << choice << std::endl; 
    if (choice == 0)
        return new A();
    else if (choice == 1)
        return new B();
    else
        return new C();
}