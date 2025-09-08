# include <iostream>
# include <cctype>

using namespace std;


int main(int ac, char **av)
{
    int i = 0;
    int j;
    if (ac == 1)
    {
        cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *\n";
        return (0);
    }
    for (int i = 1; av[i]; i++)
    {
        for (int j = 0; av[i][j]; j++)
            cout << char(toupper(av[i][j]));
    }    
    cout << "\n";
}