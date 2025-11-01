#include <iostream>
#include <cmath>
using namespace std;
/*
 * fixed-point numbers
 * a way to represent real numbers(with fractions), with fixed precision
 * a fixed-point number has:
   - a fixed number of bits for the integer part
   - a fixed number of bits for the fractional part( [ 4 bits integer | 4 bits fractional ] )
 * value=stored_integer/(2f) -> 8 fractinals bits(f = 8) 
 * 
 */

class Fixed {
private:
    int value;  // here to store fixed-point value
    static const int bits = 8; // 8 fractionl bits
public:
    Fixed(float n = 0) {
        value = roundf(n * (1 << bits)); 
    }
    float toFloat() const {
        return (float)value / (1 << bits);
    }
};

int main()
{
    Fixed f(5.5f);
    cout << f.toFloat() << endl;
    return 0;
}
