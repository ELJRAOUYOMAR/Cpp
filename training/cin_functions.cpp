#include <iostream>
using namespace std;

/*
 * std::cin has error state flags that trick its heath 
 * oefbit, failbit, badbit, goodbit
*/

int main()
{
    int x;
    // std << "x = " << endl;
    cin >> x;
    if (cin.eof())  // eofbit flag
    {
        cout << "eof operation cancelled" << endl;
        return 1;
    }
    if (cin.fail()) // failbit flag 
    {
        cout << "logical error(type mismatch, format error)" << endl;
        return 1;
    }
    if (cin.bad()) // badbit flag
    {
        cout << "Fatal error(hardware failure, corrupted stream)" << endl;
    }
    if (cin.good())
    {
        cout << "everything is good" << endl; 
        cout << "x = " << x << endl;
    }
    return 0;
}