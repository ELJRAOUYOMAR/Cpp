#include "iter.hpp"
#include <iostream>

void printInt(int &i) {
    std::cout << i << "\t";
}

void printFloat(float &f) {
    std::cout << f << "\t";
}

void printString(std::string &s) {
    std::cout << s << "\t";
}

void printConstInt(int const &i) {
    std::cout << i << "\t";
}

template <typename T>
void printTemplate(T const &element) {
    std::cout << element << "\t";
}

int main() {
    int array[] = {1, 2, 3, 4, 5};
    iter(array, 5, printInt);
    std::cout << std::endl;
    
    float floatArray[] = {1.1, 2.2, 3.3, 4.4, 5.5};
    iter(floatArray, 5, printFloat);
    std::cout << std::endl;

    std::string stringArray[] = {"Python", "C", "C++", "GoLang"};
    iter(stringArray, 4, printString);
    std::cout << std::endl;

    // non-const array + function taking a const refenrence
    iter(array, 5, printConstInt);
    std::cout << std::endl;
    
    // const array + function taking a const reference
    int const constArray[] = {10, 20, 30};
    iter(constArray, 3, printConstInt);
    std::cout << std::endl;

    // third parameter as an intantiated function template
    iter(array, 5, printTemplate<int>);
    std::cout << std::endl;

    return 0;
}