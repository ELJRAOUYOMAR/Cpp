 #ifndef MUTANT_STACK_HPP
#define MUTANT_STACK_HPP

#include <stack>
#include <vector>

template <typename T>
class MutantStack : public std::stack<T, std::vector<T> > {
public:
    typedef typename std::vector<T>::iterator iterator;

    MutantStack() : std::stack<T, std::vector<T> > {}

    MutantStack(const MutantStack& other)
        : std::stack<T, std::vector<T> >(other) {}
    
    MutantStack& operator=(const MutantStack& other) {
        if (this !=  &other)
            std::stack<T, std::vector<T> >::operator=(other);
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