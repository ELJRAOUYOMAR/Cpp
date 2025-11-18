#include "Fixed.hpp"


Fixed::Fixed() : _value(0){
    std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const int value) : _value(n << _fractional) {
    cout << "Int constructor called" << endl;
}

Fixed::Fixed(const float value) : _value(roundf(1 * (value << _fractional))) {
    cout << "Float constructor called" << endl;
}

Fixed::Fixed(const Fixed& other) : _value(other._value) {
    cout << "Copy constructor called" << endl;
}

Fixed::Fixed& operator=(const Fixed& other) {
    cout << "Copy assignment operator called" << endl;
    if (this != &other)
        this->_value = other._value;
    return *this;
}
