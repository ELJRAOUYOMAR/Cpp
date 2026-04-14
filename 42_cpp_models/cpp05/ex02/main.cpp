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

    std::cout << "--------------------------------------" << std::endl;
    // --- Test 4: why static seeded matters ---
    // Without the static guard, srand() would be called on every executeForm()
    // Since time() has 1-second resolution, all calls within the same second
    // would get the SAME seed -> always the same outcome (all success or all fail).
    // The static flag ensures srand() runs only once, so each call gets a
    // truly independent random result.
    std::cout << "\n--- Test 4: rapid successive executions (static seeded matters) ---" << std::endl;
    try {
        Bureaucrat boss("Boss", 1);

        RobotomyRequestForm r1("Robot-1");
        RobotomyRequestForm r2("Robot-2");
        RobotomyRequestForm r3("Robot-3");
        RobotomyRequestForm r4("Robot-4");
        RobotomyRequestForm r5("Robot-5");

        boss.signForm(r1);
        boss.signForm(r2);
        boss.signForm(r3);
        boss.signForm(r4);
        boss.signForm(r5);

        // All executed within the same second.
        // WITHOUT static guard: srand(time(NULL)) is called each time,
        //   same seed each time -> rand() returns same value -> identical outcome for all.
        // WITH static guard: srand is called only once on r1,
        //   rand() advances its sequence independently for r2..r5 -> mixed results.
        boss.executeForm(r1);
        boss.executeForm(r2);
        boss.executeForm(r3);
        boss.executeForm(r4);
        boss.executeForm(r5);
    }
    catch (std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
    return 0;
}