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
    Fixed& operator=(const Fixed& other);
    ~Fixed();

    float toFloat( void ) const;    
    int toInt( void ) const;
    int getRawBits(void) const;
    void setRawBits(int const raw);

    // comparaison operators
    bool operator>(const Fixed& other) const;
    bool operator<(const Fixed& other) const;
    bool operator>=(const Fixed& other) const;
    bool operator<=(const Fixed& other) const;
    bool operator==(const Fixed& other) const;
    bool operator!=(const Fixed& other) const;

    // arithmetic operators
    Fixed operator+(const Fixed& other) const;
    Fixed operator-(const Fixed& other) const;
    Fixed operator*(const Fixed& other) const;
    Fixed operator/(const Fixed& other) const;

    // Increment/Decrement operators
    Fixed& operator++();    // pre-increment
    Fixed operator++(int);    // posr-increment
    Fixed& operator--();    // pre-decrement
    Fixed operator--(int);    // post-decrement

    // Static min/max functions
    static Fixed& min(Fixed& num1, Fixed& num2);
    static const Fixed& min(const Fixed& num1, const Fixed& num2);
    static Fixed& max(Fixed& num1, Fixed& num2);
    static const Fixed& max(const Fixed& num1, const Fixed& num2);

};

std::ostream& operator<<(std::ostream& os, const Fixed& other);