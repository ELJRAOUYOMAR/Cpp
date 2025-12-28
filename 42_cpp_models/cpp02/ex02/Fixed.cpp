#include "Fixed.hpp"


Fixed::Fixed() : _value(0){
}

Fixed::Fixed(const int value) : _value(value << _fractional) {
}

Fixed::Fixed(const float value) : _value(roundf(value * (1 << _fractional))) {
}

Fixed::Fixed(const Fixed& other) : _value(other._value) {
}

Fixed::~Fixed() {
}

Fixed& Fixed::operator=(const Fixed& other) {
    if (this != &other)
        this->_value = other._value;
    return *this;
}

// we don't use the right shift operator >> becuase it works on integer type, not floating-point types.
/*
For integers, these give the same result:
int a = 384;
int result1 = a >> 8;           // = 1
int result2 = a / (1 << 8);     // = 1  (same!)
*/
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

// comparaison operators
bool Fixed::operator>(const Fixed& other) const {
    return this->_value > other._value; 
}

bool Fixed::operator<(const Fixed& other) const {
    return this->_value < other._value; 
}

bool Fixed::operator>=(const Fixed& other) const {
    return this->_value >= other._value; 
}

bool Fixed::operator<=(const Fixed& other) const {
    return this->_value <= other._value; 
}

bool Fixed::operator==(const Fixed& other) const {
    return this->_value == other._value; 
}

bool Fixed::operator!=(const Fixed& other) const {
    return this->_value != other._value; 
}

// arithmetic operators
Fixed Fixed::operator+(const Fixed& other) const {
    Fixed res;
    res._value = this->_value + other._value;
    return res;
}

Fixed Fixed::operator-(const Fixed& other) const {
    Fixed res;
    res._value = this->_value - other._value;
    return res;
}

Fixed Fixed::operator*(const Fixed& other) const {
    Fixed res;
    // Multiply and shift back by _fractional bits to maintain fixed-point format
    res._value = (this->_value * other._value) >> _fractional;
    return res;
}

Fixed Fixed::operator/(const Fixed& other) const {
    Fixed res;
    // Shift left before division to maintain fixed-point format
    res._value = (this->_value << _fractional) / other._value;
    return res;
}

// Increment/Decrement operators
Fixed& Fixed::operator++() {
    this->_value++;
    return *this;
}

Fixed Fixed::operator++(int) {
    // Post-increment: return old value, then increment
    Fixed tmp(*this);
    this->_value++;
    return tmp;
}

Fixed& Fixed::operator--() {
    this->_value--;
    return *this;
}

Fixed Fixed::operator--(int) {
    // Post-increment: return old value, then increment
    Fixed tmp(*this);
    this->_value--;
    return tmp;
}

// static min/max funcs
Fixed& Fixed::min(Fixed& num1, Fixed& num2) {
    return (num1 < num2) ? num1 : num2; 
}

const Fixed& Fixed::min(const Fixed& num1, const Fixed& num2) {
    return (num1 < num2) ? num1 : num2; 
}

Fixed& Fixed::max(Fixed& num1, Fixed& num2) {
    return (num1 > num2) ? num1 : num2; 
}

const Fixed& Fixed::max(const Fixed& num1, const Fixed& num2) {
    return (num1 > num2) ? num1 : num2; 
}
