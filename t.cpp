#include "Fixed.hpp"
#include <cmath>

// Default constructor
Fixed::Fixed() : _value(0) {
    std::cout << "Default constructor called" << std::endl;
}

// Int constructor
Fixed::Fixed(const int n) : _value(n << _fractionalBits) {
    std::cout << "Int constructor called" << std::endl;
}

// Float constructor
Fixed::Fixed(const float f) : _value(roundf(f * (1 << _fractionalBits))) {
    std::cout << "Float constructor called" << std::endl;
}

// Copy constructor
Fixed::Fixed(const Fixed& other) : _value(other._value) {
    std::cout << "Copy constructor called" << std::endl;
}

// Destructor
Fixed::~Fixed() {
    std::cout << "Destructor called" << std::endl;
}

// Copy assignment operator
Fixed& Fixed::operator=(const Fixed& other) {
    std::cout << "Copy assignment operator called" << std::endl;
    if (this != &other) {
        this->_value = other._value;
    }
    return *this;
}

// Get raw bits
int Fixed::getRawBits(void) const {
    return this->_value;
}

// Set raw bits
void Fixed::setRawBits(int const raw) {
    this->_value = raw;
}

// Convert to float
float Fixed::toFloat(void) const {
    return static_cast<float>(this->_value) / (1 << _fractionalBits);
}

// Convert to int
int Fixed::toInt(void) const {
    return this->_value >> _fractionalBits;
}

// Insertion operator overload
std::ostream& operator<<(std::ostream& out, const Fixed& fixed) {
    out << fixed.toFloat();
    return out;
}