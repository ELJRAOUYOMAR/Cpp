# include <iostream>

using namespace std;

int main()
{
    float nbr = 5.5;
    int nbr2 = 8;
    
    cout << "nbr            = " << nbr << endl; 
    cout << "nbr in integer = " << int(nbr) << endl; // using the value inside ()
    cout << "nbr in integer = " << (int)nbr << endl; // using the type inside ()
    cout << "nbr in integer = " << static_cast<int>(nbr) << endl;  // using static_cast
    
    cout << "nbr2 with ','  = " << static_cast<float>(nbr2) << endl;
    return 0;
}