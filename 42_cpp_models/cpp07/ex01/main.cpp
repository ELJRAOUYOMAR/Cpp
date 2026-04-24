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
    return 0;
}