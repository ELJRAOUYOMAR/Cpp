#include <iostream>
#include <iomanip>

class Fixed {
    int _value;
    static const _fractional = 8;
    
    Fixed();
    Fixed(const int& value);
    Fixed(const Fixed& other);
    Fixed& operator=(const Fixed& other);
    ~Fixed();
    

};