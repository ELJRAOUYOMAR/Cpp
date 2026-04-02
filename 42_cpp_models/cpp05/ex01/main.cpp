#include "Form.hpp"
#include "Bureaucrat.hpp"
#include <iostream>

int main()
{
    // Successed Test
    try {
        Bureaucrat alice("Alice", 3);
        Form rrf("RR-f42", 5, 10);

        std::cout << alice << std::endl;
        std::cout << rrf << std::endl;

        alice.signForm(rrf);
        std::cout << rrf << std::endl;
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    // Failed Test
    try {
        Bureaucrat bob("Bob", 75);
        Form contract("Contract", 50, 10);

        std::cout << bob << std::endl;
        std::cout << contract << std::endl;

        bob.signForm(contract);
        std::cout << contract << std::endl;
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}


