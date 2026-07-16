#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <algorithm>
#include <stdexcept>
#include <sstream>

template <typename T>
typename T::iterator easyfind(T& container, int value) {
    typename T::iterator it = std::find(container.begin(), container.end(), value);
    if (it == container.end()) {
        std::ostringstream oss;
        oss << value << " not found in the container"; 
        throw std::runtime_error(oss.str());
    }
    return it;
}

template <typename T>
typename T::const_iterator easyfind(const T& container, int value) {
    typename T::const_iterator it = std::find(container.begin(), container.end(), value);
    if (it == container.end()) {
        std::ostringstream oss;
        oss << value << " not found in the container"; 
        throw std::runtime_error(oss.str());
    }
    return it;
}

#endif