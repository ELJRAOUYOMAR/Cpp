#include "RPN.hpp"
#include <sstream>
#include <stdexcept>
#include <cstdlib>

RPN::RPN() {}

RPN::RPN(const RPN &other) : _stack(other._stack) {}

RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
        _stack = other._stack;
    return *this;
}

RPN::~RPN() {}

bool RPN::isOperator(const std::string &token) const
{
    return (token == "+" || token == "-" || token == "*" || token == "/");
}

int RPN::applyOp(int a, int b, const std::string &op) const
{
    if (op == "+")
        return a + b;
    if (op == "-")
        return a - b;
    if (op == "*")
        return a * b;
    if (op == "/")
    {
        if (b == 0)
            throw std::runtime_error("Error");
        return a / b;
    }
    throw std::runtime_error("Error");
}

int RPN::evaluate(const std::string &expression)
{
    std::istringstream iss(expression);
    std::string token;

    while (_stack.size())
        _stack.pop();

    while (iss >> token)
    {
        if (isOperator(token))
        {
            if (_stack.size() < 2)
                throw std::runtime_error("Error");
            int b = _stack.top();
            _stack.pop();
            int a = _stack.top();
            _stack.pop();
            _stack.push(applyOp(a, b, token));
        }
        else
        {
            if (token.size() > 1 && !(token.size() == 2 && token[0] == '-'))
                throw std::runtime_error("Error");
            for (std::size_t i = 0; i < token.size(); ++i)
            {
                if (i == 0 && token[i] == '-' && token.size() > 1)
                    continue;
                if (!std::isdigit(static_cast<unsigned char>(token[i])))
                    throw std::runtime_error("Error");
            }
            int num = std::atoi(token.c_str());
            if (num >= 10 || num <= -10)
                throw std::runtime_error("Error");
            _stack.push(num);
        }
    }

    if (_stack.size() != 1)
        throw std::runtime_error("Error");

    return _stack.top();
}
