#include "RobotomyRequestForm.hpp"
#include <cstdlib>  // std::rand
#include <ctime>    // std::time

RobotomyRequestForm::RobotomyRequestForm()
    : AForm("RobotomyRequestForm", 72, 45), _target("default") {}

RobotomyRequestForm::RobotomyRequestForm(const std::string& target)
    : AForm("RobotomyRequestForm", 72, 45), _target(target) {}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm& other)
    : AForm(other), _target(other._target) {}

RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm& other) {
    if (this != &other) {
        AForm::operator=(other);
        _target = other._target;
    }
    return *this;
}

RobotomyRequestForm::~RobotomyRequestForm() {}

void RobotomyRequestForm::makeAction() const {
    std::cout << "DZZZZZ DZZZZZZZZZ VZZZZZZ... (drilling noises)" << std::endl;

    // Seed only once using a static flag
    static bool already_seeded = false;
    if (!already_seeded) {
        std::srand(std::time(NULL));
        already_seeded = true;
    }

    if (std::rand() % 2)
        std::cout << _target << " has been robotomized successfully!" << std::endl;
    else
        std::cout << _target << " robotomy failed." << std::endl;
}