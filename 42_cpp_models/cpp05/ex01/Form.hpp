#include <iostream>
#include <exception>
#include "Bureaucrat.hpp"

class Form {
private:
    const std::string &_name;
    bool _is_signed;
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

    class GradeTooHighException : public std::exception {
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

std::ostream& operator<<(std::ostream& os, Form& f);