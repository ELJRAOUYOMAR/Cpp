#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

Intern::Intern() {}

Intern::Intern(const Intern&) {}

Intern& Intern::operator=(const Intern&) { return *this; };

Intern::~Intern() {}

AForm* Intern::makeForm(const std::string& formName, const std::string& formTarget) const {
    std::string names[3] = {
        "shrubbery form",
        "robotomy request",
        "presidential form"
    };

    for (int i = 0; i < 3; i++) {
        if (formName == names[i]) {
            std::cout << "Intern creates " << formName << std::endl;
            switch (i)
            {
                case 0 : return new ShrubberyCreationForm(formTarget);
                case 1 : return new RobotomyRequestForm(formTarget);
                case 2 : return new PresidentialPardonForm(formTarget);
            }
        }
    }

    std::cout << "Error: Unkown form '" << formName << "'" << std::endl;
    return NULL;
}
