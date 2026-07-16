#include <iostream>
#include <vector>
#include <list>
#include "easyfind.hpp"

int main() {
    int vecArr[] = {0, 1, 2, 3, 4, 5};
    std::vector<int> vec(vecArr, vecArr + sizeof(vecArr) / sizeof(vecArr[0]));
    int lstArr[] = {10, 20, 30, 40, 50};
    std::list<int> lst(lstArr, lstArr + sizeof(lstArr) / sizeof(lstArr[0]));

    try {
        easyfind(vec, 3);
        std::cout << "3 found in the vector." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }

    try {
        easyfind(vec, 42);
        std::cout << "42 found in the vector." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }

    try {
        easyfind(lst, 30);
        std::cout << "30 found in the list." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }

    try {
        easyfind(lst, 30000);
        std::cout << "30000 found in the list." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }

    const std::vector<int> cvec(vecArr, vecArr + sizeof(vecArr) / sizeof(vecArr[0]));
    try {
        easyfind(cvec, 4);
        std::cout << "4 found in the const vector." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }

    try {
        easyfind(cvec, 999);
        std::cout << "999 found in the const vector." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}