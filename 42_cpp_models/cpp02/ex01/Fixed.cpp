#include "Fixed.hpp"


Fixed::Fixed() : _value(0){
    std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const int value) : _value(value << _fractional) {
    cout << "Int constructor called" << endl;
}

Fixed::Fixed(const float value) : _value(roundf(value * (1 << _fractional))) {
    cout << "Float constructor called" << endl;
}

Fixed::Fixed(const Fixed& other) : _value(other._value) {
    cout << "Copy constructor called" << endl;
}

Fixed::~Fixed() {
    std::cout << "Destructor called" << std::endl;
}

Fixed& Fixed::operator=(const Fixed& other) {
    cout << "Copy assignment operator called" << endl;
    if (this != &other)
        this->_value = other._value;
    return *this;
}
    
float Fixed::toFloat( void ) const {
    return float(this->_value) / (1 << _fractional);
}

int Fixed::toInt( void ) const {
    return this->_value >> _fractional;
}

std::ostream& operator<<(ostream& os ,const Fixed& other) {
    os << other.toFloat();
    return os;
}

int Fixed::getRawBits(void) const {
    return this->_value;
}

void Fixed::setRawBits(int const raw) {
    this->_value = raw;
}


