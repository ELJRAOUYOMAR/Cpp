#include <iostream>
#include <vector>

using namespace std;
/*
 * A vector in C++ is like a resizable array(dynamically grow in size).
*/

int main()
{
    // create vector
    vector<string> cars = {"Mercedes", "BMW", "Tesla"};

    // print elements
    for (string car: cars) {
        cout << car << endl;
    }
    
    // access element using built-in functions
    cout << "- the first element is " << cars.front() << endl;
    cout << "- the last element is " << cars.back() << endl;
    // access element at a specified index
    cout << "- the element in the index 1 is " << cars.at(1) << endl;

    // change vactor element
    cars[2] = "Audi";
    cout << "- the car of index 2 is " << cars[2] << endl;
    // at() is safer
    cars.at(2) =  "Tesla";
    cout << "- the car of index 2 is  " << cars[2] << " now" << endl;
    
    cout << "######################\n";
    
    // add element
    cars.push_back("Mitsubishi");
    cars.push_back("Volvo");
    for (string car : cars)
    {
        cout << ". " << car << endl;
    }
    cout << "######################\n";
    // remove element, use also size() function to get how many element in the vector
    cars.pop_back();
    cout << cars.size() << endl;
    for (int i = 0; i < cars.size(); i++)
    {
        cout << "-> " << cars[i] << endl;
    }

    // 
    
    return 0;
}