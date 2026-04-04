#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#include "AForm.hpp"
#include <iostream>
#include <exception>

# define HIGH_GRADE "this grade is to high, it must be  greater or equal 1(>=1)"
# define LOW_GRADE "this grade is to low, it must be fewer or equal to 150(<=150)"


class Bureaucrat {
private:  
    const std::string _name;
    int _grade;

public:
    // OCF
    Bureaucrat();
    Bureaucrat(const std::string& name, int grade);
    Bureaucrat(const Bureaucrat& other);
    Bureaucrat& operator=(const Bureaucrat& other);
    ~Bureaucrat();

    // nested exception classes
    class GradeTooHighException: public std::exception {
    public:
        virtual const char* what() const throw();
    };

    class GradeTooLowException : public std::exception {
    public:
        virtual const char* what() const throw();
    };

    // getters
    const std::string& getName() const;
    int getGrade() const;

    // Grade modifiers
    void incrementGrade();
    void decrementGrade();

    // sign Form
    void signForm(AForm& form);
    void executeForm(AForm const& form);

};

std::ostream& operator<<(std::ostream& os, const Bureaucrat& b);

#endif