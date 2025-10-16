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
    MyClass(){}
    //  this is useless here, because the default copy constrictor can does this, but just to know how it works
    MyClass(const MyClass& other) {
      cout << "copy constructor has ben called" << endl;
      // this->nbre = other.nbre;
    }
    // other method 
    // MyClass(const MyClass& other) : nbre(other.nbre) {
    //   cout << "copy constructor has ben called" << endl;
    // }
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