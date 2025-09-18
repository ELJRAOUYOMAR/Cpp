# include "contact.hpp"
# include "phonebook.hpp"

int main()
{
    /* varibale declaration */
    PhoneBook phonebook;
    string  command;

    /* entry */
    sleep(1);   // will be deleted
    system("clear");
    sleep(1);
    cout << "welome to 80s, PhoneBook app!!!" << endl << endl;
    sleep(2);
    cout << "You can Tap one of these commands:\n-ADD\n-SEARCH\n-EXIT" << endl;

    
    /* user prompt */
    while (true)
    {
        cout << "Enter a command\n";
        getline(cin, command);
        if (cin.eof())
        {
            cout << "Exiting..." << endl;
            break;
        }
    }
    return (0);
}