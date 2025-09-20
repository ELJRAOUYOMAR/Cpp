# include "contact.hpp"
# include "phonebook.hpp"
# include <stdlib.h>

void    empty_msg();
bool    isValidInput(const string& input);
string  getInput(const string &prompt);
void    addContact(PhoneBook &phonebook);
void    searchContact(PhoneBook& phonebook);

int main()
{
    PhoneBook phonebook;
    string  command;

    sleep(1);   // will be deleted
    system("clear");
    sleep(1);
    cout << "welome to 80s, PhoneBook app!!!" << endl << endl;
    sleep(2);
    cout << "You can Tap one of these commands:\n-ADD\n-SEARCH\n-EXIT" << endl;
    
    while (true)
    {
        cout << "Enter a command\n";
        getline(cin, command);
        // if (cin.eof())
        // {
        //     cout << "Exiting..." << endl;
        //     break;
        // }

        /* commands */
        if (command == "ADD")
            addContact(phonebook);
        else if (command == "SEARCH")
            searchContact(phonebook);
        else if (command == "EXIT")
        {
            cout << "have a Nice time" << endl;
            break;
        }
        else
        {
            system("clear");
            cout << "for now, we have just three commands\n-ADD-SEARCH-EXIT\n";
        }
    }
    return (0);
}

void    addContact(PhoneBook &phonebook)
{
    Contact contact;
    string input;

    do
    {
        input = getInput("Pls, your first name:\n");
        if (!isValidInput(input))
            empty_msg();        
    }   while (!isValidInput(input));
    contact.setFirstName(input);

    do {
        input = getInput("Pls, Your last name:\n");
        if (!isValidInput(input))
            empty_msg();
    }   while (!isValidInput(input));
    contact.setLastName(input);

    do {
        input = getInput("Pls, Your nick name:\n");
        if (!isValidInput(input))
            empty_msg();
    }   while (!isValidInput(input));
    contact.setNickName(input);

    do {
        input = getInput("Pls, Your phone number:\n");
        if (!isValidInput(input))
            empty_msg();
    }   while (!isValidInput(input));
    contact.setPhoneNumber(input);
    
    do {
        input = getInput("Pls, Enter the darkset secret:\n");
        if (!isValidInput(input))
            empty_msg();
    }   while (!isValidInput(input));
    contact.setDarkestSecret(input);

    phonebook.addContact(contact);
}

void    searchContact(PhoneBook& phonebook)
{
    string input;
    int index;

    if (phonebook.getContactCount() == 0)
    {
        cout << "no contact available!!!" << endl;
        return ;
    }
    phonebook.displayContacts();
    cout << "Enter an index of a specific contact" << endl;
    getline(cin, input);
    try {
        // convert the std::string to a C-style string using .c_str() before passing it to atoi.
        index = atoi(input.c_str());
    }
    catch (exception& e) {
        cout << "The Index should be number!!!\n, try to enter a valid number" << endl;
        return ;
    }
    phonebook.displayContactInfo(index);

}

string  getInput(const string &prompt)
{
    string input;
    
    cout << prompt;
    getline(cin, input);
    return input;
}

bool    isValidInput(const string& input)
{
    if (input.empty())
        return false;
    
    // check if input has a charactere not just whitespace
    for (size_t i = 0; i < input.length(); i++)
    {
        if (input[i] != ' ' && input[i] != '\t')
            return  true;
    }

    return false;
}

void    empty_msg()
{
    cout << "at least one charactere, try again" << endl;
}