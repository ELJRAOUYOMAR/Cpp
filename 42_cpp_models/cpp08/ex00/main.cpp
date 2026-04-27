#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include "easyfind.hpp"

int main() {
    int vecArr[] = {0, 1, 2, 3, 4, 5};
    std::vector<int> vec(vecArr, vecArr + sizeof(vecArr) / sizeof(vecArr[0]));
    int lstArr[] = {10, 20, 30, 40, 50};
    std::list<int> lst(lstArr, lstArr + sizeof(lstArr) / sizeof(lstArr[0]));
    int deqArr[] = {100, 200, 300, 400, 500};
    std::deque<int> deq(deqArr, deqArr + sizeof(deqArr) / sizeof(deqArr[0]));

    try {
        easyfind(vec, 3);
        std::cout << "3 found in the vector." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }
    
    try {
        easyfind(lst, 30000);
        std::cout << "30000 found in the vector." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }

    try {
        easyfind(deq, 300);
        std::cout << "300 found in the vector." << std::endl;
    }
    catch ( const std::runtime_error& e ) {
        std::cout << e.what() << std::endl;
    }
    
    return 0;
}