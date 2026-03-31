#include "Form.hpp"


Form::Form() : _name("unkown"), _signed(false), _gradeToSign(150), _gradeToExec(150) {}

Form::Form(const std::string& name, int gradeToSign, int gradeToExec)
    : _name(name), _signed(false),
    _gradeToSign(gradeToSign), _gradeToExec(gradeToExec) {}

Form::Form(const Form& other)
    : _name(other._name), _signed(other._signed),
    _gradeToSign(other._gradeToSign), _gradeToExec(other._gradeToExec) {}

Form& Form::operator=(const Form& other) {
    if (this != &other)
        _signed = other._signed;
    return *this;
}

const char* Form::GradeTooHighException::what() const throw() {
    return HIGH_GRADE;
}

const char* Form::GradeTooLowException::what() const throw() {
    return LOW_GRADE;
}

const std::string& Form::getName() const { return this->_name; }
bool Form::isSigned() const { return _signed; }
int Form::getGradeToSign() const { return _gradeToSign; }
int Form::getGradeToExec() const { return _gradeToExec; }

void Form::beSigned(const Bureaucrat& b) {

    if (b.getGrade() > _gradeToSign)
        throw GradeTooLowException();
    _signed = true;
}

std::ostream& operator<<(std::ostream& os, Form& f) {
    os << f.getName() << " | "
    << "Signed:" << (f.isSigned() ? "yes" : "no")
    << " | "
    << "Grade To Sign: " << f.getGradeToSign()
    << " | "
    << "Grade To Execute: " << f.getGradeToExec();
}
