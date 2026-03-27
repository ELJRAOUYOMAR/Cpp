#include <iostream>

class MyException : public std::exception {
public:
    const char *what() const noexcept override {
        return "My custom error occured";
    }
};

int main() {
    try
    {
        throw MyException();
    }
    catch(const MyException& e)
    {
        std::cerr << e.what() << '\n';
    }
}
