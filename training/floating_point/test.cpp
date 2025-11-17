#include <iostream>
#include <iomanip>


int main() {
    float a = 0.1f;
    float b = 0.2f;
    float c = a + b;

    // printf("%.17\n", z);
    std::cout << std::setprecision(17) << c << std::endl;

    return 0;
}