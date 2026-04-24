#include <iostream>

using namespace std;

template <typename T> // define T as template to use it 
// T like a palceholder that can be substituted like int, double, float...

// create a generic function (function template)
T add(T num1, T num2) {
    return num1 + num2;
}

// create a generic class (class template)
template <typename TC>

class Calculator {
public:
    TC add(TC a, TC b) {
        return a + b;
    }

    TC substract(TC a, TC b) {
        return a - b;
    }

    TC division(TC a, TC b) {
        if (b == 0)
        {
            cout << "division by 0 !!!!!!!!!"  << endl;
            return -1;
        }
        return a / b;
    }

    TC multiplication(TC a, TC b) {
        return a * b;
    }
};

int main()
{
    // T marks as float here
    cout << add(23.4, 2.4) << endl;
    
    Calculator<int> intCalculatror;
    cout << intCalculatror.add(9, 2) << endl;
    cout << intCalculatror.substract(9, 2) << endl;
        
    Calculator<float> floatCalculator;
    cout << floatCalculator.add(2.3, 2.3) << endl;
    cout << floatCalculator.substract(3.3, 2.2) << endl;
    
    // Calculator<int> 
    return 0;
}