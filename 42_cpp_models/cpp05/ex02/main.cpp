#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

int main() {
    // --- Test 1: sign and execute shrubbery ---
    try {
        Bureaucrat bob("Bob", 1);
        ShrubberyCreationForm shrubbery("garden");

        bob.signForm(shrubbery);
        bob.executeForm(shrubbery);
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    // --- Test 2: execute without signing ---
    try {
        Bureaucrat bob("Bob", 1);
        RobotomyRequestForm robot("Bender");

        bob.executeForm(robot); // not signed, should fail
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    // --- Test 3: grade too low to execute ---
    try {
        Bureaucrat lowGuy("LowGuy", 150);
        Bureaucrat highGuy("HighGuy", 1);
        PresidentialPardonForm pardon("Zaphod");

        highGuy.signForm(pardon);
        lowGuy.executeForm(pardon); // signed but lowGuy can't execute
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}