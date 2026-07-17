#include "Span.hpp"
#include <iostream>
#include <ctime>

int main()
{
    Span sp = Span(5);
    sp.addNumber(6);
    sp.addNumber(3);
    sp.addNumber(17);
    sp.addNumber(9);
    sp.addNumber(11);
    std::cout << sp.shortestSpan() << std::endl;
    std::cout << sp.longestSpan() << std::endl;

    // large-scale test using addRange
    std::srand(std::time(0));
    unsigned int N = 10000;
    Span bigSpan(N);
    std::vector<int> numbers;
    for (unsigned int i = 0; i < N; ++i)
        numbers.push_back(std::rand());

    bigSpan.addRange(numbers.begin(), numbers.end());
    std::cout << "Shortest: " << bigSpan.shortestSpan() << std::endl;
    std::cout << "Longest: " << bigSpan.longestSpan() << std::endl;

    // exception tests
    try {
        Span full(2);
        full.addNumber(1);
        full.addNumber(2);
        full.addNumber(3); // will throw
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }

    try {
        Span empty(3);
        empty.shortestSpan(); // will throw, no numbers
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }

    try {
        std::vector<int> tooMany(10, 1);
        Span small(3);
        small.addRange(tooMany.begin(), tooMany.end()); // should throw
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }

    return 0;
}