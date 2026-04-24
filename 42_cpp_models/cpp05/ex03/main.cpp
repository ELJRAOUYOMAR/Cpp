#include "Bureaucrat.hpp"
#include "Intern.hpp"
#include "AForm.hpp"
#include <iostream>

int main() {
    Intern Tofik;
    AForm* form;

    std::cout << "--- Robotomy Test ---" << std::endl;
    form = Tofik.makeForm("robotomy form", "Bender");
    if (form) {
        std::cout << *form << std::endl;
        delete form;
    }

    std::cout << "\n--- Shrubbery Test ---" << std::endl;
    form = Tofik.makeForm("shrubbery form", "home");
    if (form) {
        std::cout << *form << std::endl;
        delete form;
    }

    std::cout << "\n--- Presidential Test ---" << std::endl;
    form = Tofik.makeForm("presidential form", "Zaphod");
    if (form) {
        std::cout << *form << std::endl;
        delete form;
    }

    std::cout << "\n--- Unkown form Test ---" << std::endl;
    form = Tofik.makeForm("unkown form", "no one");
    if (!form)
        std::cout << "No form created" << std::endl;
    
    std::cout << "\n --- test everything Test ---" << std::endl;
    try {
        Bureaucrat molChi("director", 1);
        AForm* rrf = Tofik.makeForm("robotomy request", "Marvin");
        if (rrf) {
            molChi.signForm(*rrf);
            molChi.executeForm(*rrf);
            delete rrf;
        }
    }
    catch (std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    return 0;
}