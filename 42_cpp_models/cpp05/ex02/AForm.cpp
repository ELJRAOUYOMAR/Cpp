#include "Bureaucrat.hpp"
#include "AForm.hpp"

AForm::AForm() : _name("unkown"), _signed(false), _gradeToSign(150), _gradeToExec(150) {}

AForm::AForm(const std::string&   name, int gradeToSign, int gradeToExec)
    : _name(name), _signed(false),
    _gradeToSign(gradeToSign), _gradeToExec(gradeToExec) {}

AForm::AForm(const AForm& other)
    : _name(other._name), _signed(other._signed),
    _gradeToSign(other._gradeToSign), _gradeToExec(other._gradeToExec) {}

AForm& AForm::operator=(const AForm& other) {
    if (this != &other)
        _signed = other._signed;
    return *this;
}

AForm::~AForm() {}

const char* AForm::GradeTooHighException::what() const throw() {
    return "AForm grade is too high(must be >= 1)";
}

const char* AForm::GradeTooLowException::what() const throw() {
    return "AForm grade is too low(bureaucrat not high enough rank)";
}

const char* AForm::FormNotSignedException::what() const throw() {
    return "AForm is not signed";
}

const std::string& AForm::getName() const { return this->_name; }
bool AForm::isSigned() const { return _signed; }
int AForm::getGradeToSign() const { return _gradeToSign; }
int AForm::getGradeToExec() const { return _gradeToExec; }

void AForm::beSigned(const Bureaucrat& b) {
    if (b.getGrade() > _gradeToSign)
        throw GradeTooLowException();
    _signed = true;
}

void AForm::execute(Bureaucrat const& executor) const {
    if (!_signed) 
        throw FormNotSignedException();
    if (executor.getGrade() >_gradeToExec)
        throw GradeTooLowException();
    makeAction();
}

std::ostream& operator<<(std::ostream& os, const AForm& f) {
    os << f.getName() << " | "
    << "Signed:" << (f.isSigned() ? "yes" : "no")
    << " | "
    << "Grade To Sign: " << f.getGradeToSign()
    << " | "
    << "Grade To Execute: " << f.getGradeToExec();
    return os;
}
