#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

int main() {
    std::cout <<  "--- Test 1: sign and execute shrubbery ---" << std::endl;

    try {
        Bureaucrat bob("Bob", 1);
        ShrubberyCreationForm shrubbery("garden");

        bob.signForm(shrubbery);
        bob.executeForm(shrubbery);
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    std::cout << "\n--- Test 2: execute without signing ---" << std::endl;
    
    try {
        Bureaucrat bob("Bob", 1);
        RobotomyRequestForm robot("Bender");

        bob.executeForm(robot); // not signed, should fail
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    std::cout << "\n--- Test 3: grade too low to execute --- " << std::endl;
    
    try {
        Bureaucrat lowPerson("LowPerson", 150);
        Bureaucrat highPerson("HighPerson", 1);
        PresidentialPardonForm pardon("Zaphod");

        highPerson.signForm(pardon);
        highPerson.executeForm(pardon);
        
        lowPerson.signForm(pardon);
        lowPerson.executeForm(pardon); // signed but lowGuy can't execute
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}