# include "Fixed.hpp"

Fixed::Fixed() {
    _value = 0;
    std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const Fixed& other) {
    (void)other;
    std::cout << "Copy constructor called" << std::endl;
    *this = other; // safe, calls operator=
}

Fixed& Fixed::operator=(const Fixed& other) {
    // (void)other;
    std::cout << "Copy assignment operator called" << std::endl;
    if (this != &other) // ensures we don’t copy into ourselves.
        _value = other.getRawBits();ls
        
    return *this;
}

Fixed::~Fixed() {
    std::cout << "Destructor called" << std::endl;
}

int Fixed::getRawBits( void ) const {
    std::cout <<  "getRawBits member function called" << std::endl;
    return _value;
}

void Fixed::setRawBits( int const raw ) {
        _value = raw;
}