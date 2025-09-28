# include <iostream>

using namespace std;

int main()
{
    string brain = "HI THIS IS BRAIN";
    // pointer to brain
    string *stringPTR = &brain;
    // reference to brain
    string &stringREF = brain;

    // adresses
    cout << "adresse of brain : " << &brain << endl;
    cout << "adresse of brain held by stringPTR: " << stringPTR << endl;
    cout << "adresse of brain held by stringREF:" << &stringREF << endl << endl;

    // values
    cout << "value of brain: " << brain << endl;
    cout << "value pointed to by stringPTR : " << *stringPTR << endl;
    cout << "value pointed to by stringREF : " << stringREF << endl;

    return 0;
}