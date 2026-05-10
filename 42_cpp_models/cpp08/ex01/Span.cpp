#include "Span.hpp"
#include <limits>


Span::Span(unsigned int N) : _max(N) { _numbers.reserve(N); }


Span::Span(const Span& other) : _max(other._max), _numbers(other._numbers) {}

Span &Span::operator=(const Span& other) {
    if (this != &other)
    {
        _max = other._max;
        _numbers = other._numbers;
    }
    return *this;
}

Span::~Span() {}


void Span::addNumber(int number) {
    if (_numbers.size() >= _max)
        throw std::out_of_range("Span is full");
    _numbers.push_back(number);
}

int Span::shortestSpan() {
    if (_numbers.size() < 2)
        throw std::logic_error("Not enough numbers to find a span, need at least 2");
    
    // sort the numbers(as copy) to find the shortest span
    std::vector<int> sorted(_numbers);
    std::sort(sorted.begin(), sorted.end());
    
    int minSpan = sorted[1] - sorted[0];
    // int minSpan = std::numeric_limits<int>::max(); // we can compare with max
    for (size_t i = 1; i < sorted.size(); ++i) {
        int span = sorted[i] - sorted[i - 1];
        if (span < minSpan)
            minSpan = span;
    }
    return minSpan;
}

int Span::longestSpan() {
    if (_numbers.size() < 2)
        throw std::logic_error("Not enough numbers to find a span, need at least 2");
    int min_elmnt = *std::min_element(_numbers.begin(), _numbers.end());
    int max_elmnt = *std::max_element(_numbers.begin(), _numbers.end());
    return max_elmnt - min_elmnt;
}