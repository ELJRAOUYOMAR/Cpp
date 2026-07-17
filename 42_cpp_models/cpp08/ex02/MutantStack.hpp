#ifndef MUTANT_STACK_HPP
#define MUTANT_STACK_HPP

#include <stack>

template <typename T>
class MutantStack : public std::stack<T> {
public:
    typedef typename std::stack<T>::container_type::iterator iterator;
    
    MutantStack() {}

    MutantStack(const MutantStack& other)
        : std::stack<T>(other) {}
    
    MutantStack& operator=(const MutantStack& other) {
        if (this !=  &other)
            std::stack<T>::operator=(other);
        return *this;
    }

    ~MutantStack() {}

    iterator begin() {
        // c is a protected member inherited from std::stack
        return this->c.begin();
    }

    iterator end() {
        return this->c.end();
    }
};

#endif