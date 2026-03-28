#include <iostream>
#include <exception>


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

    

};