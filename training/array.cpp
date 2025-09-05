#include <iostream>


using namespace std;

int main()
{
    int x[3];

    // make user enter the numbers
    for (int i = 0; i < sizeof(x) / sizeof(x[0]); i++)
    {
        cout << "Enter element:";
        cin >> x[i];
    }

    //print numbers
    for (int i = 0; i < sizeof(x) / sizeof(x[0]); i++)
    {
        cout << "x[" << i + 1 << "] = " << x[i] << endl;
    }

    cout << "##########################\n";

    // using other for loop method to print numbers: i in x
    // this type of loop only available with -std=c++11 or -std=gnu++11
    for (int i : x)
    {
        cout << "x = " << endl;
    }



    return 0;
}