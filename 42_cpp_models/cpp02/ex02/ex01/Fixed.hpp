#include <iostream>
#include <cmath>

using namespace std;

class Fixed {

private:
    int _value;
    static const int _fractional = 8;

public:
    Fixed();
    Fixed(const int value);
    Fixed(const float value);
    Fixed(const Fixed& other);
    void swap(Fixed& first, Fixed& other);
    Fixed&  operator=(Fixed other);
    // Fixed& operator=(const Fixed& other);
    ~Fixed();
    float toFloat( void ) const;    
    int toInt( void ) const;
    int getRawBits(void) const;
    void setRawBits(int const raw);
};

std::ostream& operator<<(std::ostream& os, const Fixed& other);