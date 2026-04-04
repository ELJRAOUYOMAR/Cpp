#ifndef AFORM_HPP
#define AFORM_HPP

#include <iostream>
#include <exception>
#include <string>

class Bureaucrat;

class AForm {
private:
    const std::string _name;
    bool _signed;
    const int _gradeToSign;
    const int _gradeToExec;

public:
    AForm();
    AForm(const std::string& name, int gradeToSign, int gradeToExec);
    AForm(const AForm& other);
    AForm& operator=(const AForm& other);
    virtual ~AForm();

    class GradeTooHighException : public std::exception {
        virtual const char* what() const throw(); 
    };

    class GradeTooLowException : public std::exception {
        virtual const char* what() const throw(); 
    };

    class FormNotSignedException : public std::exception {
    public: virtual const char* what() const throw();
    };

    // getters
    const   std::string& getName()  const;
    bool    isSigned()              const;
    int     getGradeToSign()        const;
    int     getGradeToExec()        const;

    // sign the form
    void beSigned(const Bureaucrat& b);

    // Checks sign + grade, then calls makeAction()
    void execute(Bureaucrat const& executor) const;

    // Pure virtual, each subclass defines its own action
    virtual void makeAction() const = 0;
};

std::ostream& operator<<(std::ostream& os, const AForm& f);

#endif