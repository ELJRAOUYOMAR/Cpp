#include <iostream>
#include <string>
using namespace std;

/*
 * poitner to member function
 * - syntax: return_type (ClassName::*)(arg_types)
 * - declaration: return_type (ClassName::*pointer_name)(arg_types) = &ClassName::method_name;
 * - usage: with object -> (object.*pointer_name)(args) or with pointer to object -> (object_ptr->*pointer_name)(args)
 */

class Calculator {
public:
    int add( int a, int b ) { return a + b; }
    int substruct( int a, int b ) { return a - b; }
    int multiply( int a, int b ) { return a * b; }
};

int division(int a, int b) { return a / b; }

class Player {
public:
    void showScore() const {
        std::cout << "Score!" << std::endl;
    }
};



int main()
{
    // declare pointer to member funtion
    int (Calculator::*operation)(int, int);
    Calculator calculator;

    // point to add function 
    operation = &Calculator::add;
    cout << "Add: " << (calculator.*operation)(5, 3) << endl; // 8

    // point to sub function
    operation = &Calculator::substruct;
    cout << "Substruct: " << (calculator.*operation)(5, 3) << endl; // 2

    // point to multiply function
    operation = &Calculator::multiply;
    cout << "Multiply: " << (calculator.*operation) (5, 3) << endl; // 15

    // using simple pointer to function
    int(*func_operation)(int, int);
    func_operation = division; // or &division
    cout << "division: " << func_operation(9, 3) << endl; // 3

    std::cout << "##############################" << std::endl; 
    Player p;

    // pointer to member function
    void (Player::*funcPtr)() const = &Player::showScore;

    // call trough object
    (p.*funcPtr)(); // score!

    return 0;
}