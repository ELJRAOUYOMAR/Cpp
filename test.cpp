#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(std::time(NULL));
    std::cout << std::rand() << std::endl;
}