#include <iostream>

using namespace std;

int main()
{
    int nbr[2][3] = {
        {1, 2, 3},
        {10, 20 ,30}
    };

    for (auto & i : nbr) // in the first iteration i = {1, 2, 3}
    {
        cout << "###" << endl;
        for (int j : i)
            cout << j << endl;
    }
    return 0;
}