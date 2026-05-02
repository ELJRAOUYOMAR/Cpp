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
    // ofc
    Span(unsigned int N);
    Span(const Span& other);
    Span &operator=(const Span& ohter);
    ~Span();

    void addNumber(int number);
    int shortestSpan();
    int longestSpan();
};
#endif