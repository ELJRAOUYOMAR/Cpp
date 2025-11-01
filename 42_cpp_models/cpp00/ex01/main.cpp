# include "contact.hpp"
# include "phonebook.hpp"
# include <stdlib.h>
# include <string>
void    empty_msg();
bool    isValidInput(const std::string& input);
std::string  getInput(const std::string &prompt);
void    addContact(PhoneBook &phonebook);
void    searchContact(PhoneBook& phonebook);

int main()
{
    PhoneBook phonebook;
    std::string  command;

    sleep(1);   // will be deleted
    system("clear");
    sleep(1);
    std::cout << "welome to 80s, PhoneBook app!!!" << std::endl << std::endl;
    sleep(2);
    std::cout << "You can Tap one of these commands:\n-ADD\n-SEARCH\n-EXIT" << std::endl;
    
    while (true)
    {
        std::cout << "Enter a command\n";
        std::getline(std::cin, command);
        if (std::cin.eof())
        {
            std::cout << "Exiting..." << std::endl;
            break;
        }

        /* commands */
        if (command == "ADD")
            addContact(phonebook);
        else if (command == "SEARCH")
            searchContact(phonebook);
        else if (command == "EXIT")
        {
            std::cout << "Exiting with EXIT command" << std::endl;
            break;
        }
        else
        {
            system("clear");
            std::cout << "for now, we have just three commands\n-ADD-SEARCH-EXIT\n";
        }
    }
    return (0);
}

void    addContact(PhoneBook &phonebook)
{
    Contact contact;
    std::string input;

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
    std::string input;
    int index;

    if (phonebook.getContactCount() == 0)
    {
        std::cout << "no contact available!!!" << std::endl;
        return ;
    }
    phonebook.displayContacts();
    std::cout << "Enter an index of a specific contact" << std::endl;
    std::getline(std::cin, input);
    if (input.empty())
    {
        std::cout << "Enter a valid number." << std::endl;
        return;
    }
    for (size_t i = 0; i < input.length(); i++)
    {
        if (!isdigit(input[i]))
        {
            std::cout << "the input should be number!!!" << std::endl;
            return;
        }
    }
    index = atoi(input.c_str());
    phonebook.displayContactInfo(index);

}

std::string  getInput(const std::string &prompt)
{
    std::string input;
    
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

bool    isValidInput(const std::string& input)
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
    std::cout << "at least one charactere, try again" << std::endl;
}