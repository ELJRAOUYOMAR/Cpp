#include <iostream>
#include <cmath>

class Fixed {
    int _value;
    static const _fractional = 8;
    
    Fixed();
    Fixed(const int value);
    Fixed(const float value);
    Fixed(const Fixed& other);
    Fixed& operator=(const Fixed& other);
    ~Fixed();
    

};