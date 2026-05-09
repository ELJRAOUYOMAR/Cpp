#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> numbers = {10, 20, 30, 40};
    vector<int>::iterator first = numbers.begin();  // the first element
    vector<int>::iterator last = numbers.end() - 1; // the last element

    cout << "first element is " << *first << endl;
    cout << "second element is " << *(first + 1) << endl;
    cout << "third element is " << first[2] << endl;
    cout << "last element is " << *last << endl;
    cout << "before last element is " << *(last -1) << endl;
    
    advance(first, 3);    
    cout << "First element is after advance " << *first << endl;
    
    advance(first, -2);
    cout << "First element is after second advance " << *first << endl;

    cout << "vector loop" << endl;
    for (int number:numbers) {
        cout << number << "\n";
    }
    return 0;
}