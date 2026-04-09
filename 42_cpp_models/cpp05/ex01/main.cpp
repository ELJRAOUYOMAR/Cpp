#include "Form.hpp"
#include "Bureaucrat.hpp"
#include <iostream>

int main()
{
    // Successed Test
    try {
        Bureaucrat ahmed("Ahmed", 3);
        Form form_1("form 1", 5, 10);

        std::cout << ahmed << std::endl;
        std::cout << form_1 << std::endl;

        ahmed.signForm(form_1);
        std::cout << form_1 << std::endl;
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    // Failed Test
    try {
        Bureaucrat Yasser("Yasser", 75);
        Form contract("Contract", 50, 10);

        std::cout << Yasser << std::endl;
        std::cout << contract << std::endl;

        Yasser.signForm(contract);
        std::cout << contract << std::endl;
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}


