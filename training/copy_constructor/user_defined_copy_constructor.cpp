#include <iostream>

using namespace std;

/* 
 * - compiler automatically has a default copy constructor
 - If we define a copy constructor, then implicit definition 
   of the default constructor will not be provided
   by the compiler. So, we would have to manually define it too.
 */
class MyClass {
public:
    int nbre;
};

int main()
{
    // creating a MyClass object
    MyClass obj;
    obj.nbre = 12;
    cout << "original nbre = " << obj.nbre << endl;

    // creating another object using obj
    MyClass copy(obj);
    cout << "copy nbre = " << copy.nbre << endl;

    return 0;
}