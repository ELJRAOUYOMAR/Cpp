#include "Fixed.hpp"


Fixed::Fixed() {
    std::cout << "Default constructor called" << std::endl;
    this->_value = 0;
}

Fixed::Fixed(const int& value) {
    this->_value = value;   
}
