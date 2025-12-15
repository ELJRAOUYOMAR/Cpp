#include <iostream>

#include "Zombie.hpp"

int main()
{
    int N = 3;

    std::string name = "Zombie 1";
    
    Zombie* horde = zombieHorde(N, name);
    
    if (!horde) {
        std::cerr << "Failed to create zombie horde." << std::endl;
        return 1;
    }
    
    for (int i = 0; i < N; ++i) {
        horde[i].announce();
    }

    delete[] horde;
    
    return 0;
}