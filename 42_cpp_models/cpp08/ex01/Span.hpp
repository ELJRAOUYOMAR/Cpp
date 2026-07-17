#ifndef SPAN_HPP
#define SPAN_HPP

#include <stdexcept>
#include <iterator>
#include <vector>
#include <algorithm>

class Span {
private:
    unsigned int _max;
    std::vector<int> _numbers;
public:
    Span(unsigned int N);
    Span(const Span& other);
    Span &operator=(const Span& other);
    ~Span();

    void addNumber(int number);
    template <typename Iterator>
    void addRange(Iterator first, Iterator last);
    int shortestSpan();
    int longestSpan();
};

template <typename Iterator>
void Span::addRange(Iterator first, Iterator last) {
    //  how many numbers are already stored + how many you're about to add > the maximum capacity
    if (_numbers.size() + std::distance(first, last) > _max)
        throw std::out_of_range("Span: range too large to fit");
    _numbers.insert(_numbers.end(), first, last);
}

#endif