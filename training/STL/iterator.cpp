#include <iostream>
#include <vector>
using namespace std;

/* 
 * Syntax:  Container<Type>::iterator IteratorName;
*/
int main()
{
    vector<int> numbers = {13, 25, 10, 200};
    vector<int>::iterator it = numbers.begin(); // point to the first element of the vector
    auto it2 = numbers.begin() + 1;

    // dereference -> don't print the iterator, print what is point to
    cout << "first element = " << *it << endl;
    cout << "second element = " << *it2 << endl;
    cout << "numbers:" << endl;
    for (int i = 0; i < numbers.size(); i++)
    {
        cout << numbers[i] << "\t";
    }
    cout << endl;
    // here we can use iterator, not indexes
    // numbers.erase(0, 2); // Not correct, this needs iterator
    numbers.erase(numbers.begin(), numbers.begin() + 2);
    cout << "after deleteing numbers, the first element is " << *numbers.begin() << endl;
    cout << "numbers:" << endl;
    
    for (int i = 0; i < numbers.size(); i++)
    {
        cout << numbers[i] << "\t";
    }
    cout << endl;
    return 0;
}