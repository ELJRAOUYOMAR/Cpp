#ifndef FORM_HPP
#define FORM_HPP

#include <iostream>
#include <exception>
#include <string>
#include "Bureaucrat.hpp"

class Bureaucrat;

class Form {
private:
    const std::string _name;
    bool _signed;
    const int _gradeToSign;
    const int _gradeToExec;

public:
    Form();
    Form(const std::string& name, int gradeToSign, int gradeToExec);
    Form(const Form& other);
    Form& operator=(const Form& other);
    ~Form();

    class GradeTooHighException : public std::exception {
        virtual const char* what() const throw(); 
    };

    class GradeTooLowException : public std::exception {
        virtual const char* what() const throw(); 
    };

    // getters
    const   std::string& getName()  const;
    bool    isSigned()              const;
    int     getGradeToSign()        const;
    int     getGradeToExec()        const;

    // sign the form
    void beSigned(const Bureaucrat& b);
};

std::ostream& operator<<(std::ostream& os, const Form& f);

#endif