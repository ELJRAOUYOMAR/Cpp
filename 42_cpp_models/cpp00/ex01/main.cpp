# include "contact.hpp"
# include "phonebook.hpp"

void    empty_msg();
bool    isValidInput(const string& input);
string  getInput(const string &prompt);
void    addContact(PhoneBook &phonebook);
void    searchContact(PhoneBook& phonebook);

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
            cout << "for now, we have just three commands\n-ADD-SEARCH-EXIT\n";
            break; 
        }
    }
    return (0);
}

void    addContact(PhoneBook &phonebook)
{
    Contact contact;
    string input;

    // first name
    do
    {
        input = getInput("Pls, your first name:\n");
        if (!isValidInput(input))
            empty_msg();        
    }   while (!isValidInput(input));
    contact.setFirstName(input);
    
    // last name
    do {
        input = getInput("Pls, Your last name:\n");
        if (!isValidInput(input))
            empty_msg();
    }   while (!isValidInput(input));
    contact.setLastName(input);

    // nick name
    do {
        input = getInput("Pls, Your nick name:\n");
        if (!isValidInput(input))
            empty_msg();
    }   while (!isValidInput(input));
    contact.setNickName(input);

    // phone number
    do {
        input = getInput("Pls, Your phone number:\n");
        if (!isValidInput(input))
            empty_msg();
    }   while (!isValidInput(input));
    contact.setPhoneNumber(input);

    // darkest secret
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
    cout << "searching";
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