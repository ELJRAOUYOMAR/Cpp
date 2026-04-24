#include <iostream>
#include <cmath>


int main() {
    float a = 0.0f / 0.0f;
    float b = 1.0f / 0.0f;

    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;

    if (std::isnan(a))
        std::cout << "a is NaN" << std::endl;
    else 
        std::cout << "a is not NaN" << std::endl; 

    if (std::isinf(b))
        std::cout << "b is infinite" << std::endl;
    else 
        std::cout << "b is not infinite(+inf)" << std::endl; 

}
