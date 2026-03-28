#include "Bureaucrat.hpp"


int main()
{
    
    // valid infos
    try {
        Bureaucrat ahmed("ahmed", 4);
        std::cout << ahmed << std::endl;
        
        ahmed.incrementGrade(); //3
        std::cout << ahmed << std::endl;

        ahmed.decrementGrade(); // 4
        std::cout << ahmed << std::endl;
    }
    catch(std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    // Grade to high
    try {
        Bureaucrat karim("karim", 0);
    }
    catch(std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl; 
    }

    // Grade to low
    try {
        Bureaucrat yasser("yasser", 156);
    }
    catch(std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl; 
    }

    // increment past limit
    try {
        Bureaucrat yassin("yassin", 1);
        yassin.incrementGrade(); // will be 0, throws
    }
    catch(std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}