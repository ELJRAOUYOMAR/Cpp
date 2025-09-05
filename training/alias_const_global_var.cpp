# include <iostream>

using namespace std;

int nbr = 20;

int main()
{
    int x = 10;
    int& y = x;
    {
        
    }
    cout << "y = " << y << endl;
}