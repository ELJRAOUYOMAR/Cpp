#include <iostream>

int devide(int a, int b)  {
    if (b == 0)
    throw "division by zero!!";
    return a / b;
}

int main()
{
    try
    {
        std::cout << "Result = " << devide(10, 1) << std::endl;
        std::cout << "Result = " << devide(10, 0) << std::endl;
    }
    catch(const char* e)
    {
        std::cerr << "Exception caught: " << e << '\n';
    }
    
}