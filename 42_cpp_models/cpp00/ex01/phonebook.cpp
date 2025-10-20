# include "phonebook.hpp"


PhoneBook::PhoneBook() {
    contactCount = 0;
    // oldestContactIndex = 0;
}

PhoneBook::~PhoneBook() {}

void PhoneBook::addContact(const Contact& contact)
{
    if (contactCount < 8) {
        contacts[contactCount] = contact;
        contactCount++;
    }
    else {
        for (int i = 0; i < 7; i++) {
            contacts[i] = contacts[i + 1];
        }
        contacts[7] = contact; // Add new contact at the end
    }
    }
    // else {
    //     contacts[oldestContactIndex] = contact;
    //     oldestContactIndex = (oldestContactIndex + 1) % 8;
    // }

std::string trancatString(const std::string& str)
{
    if (str.length() > 10)
        return str.substr(0, 9) + ".";
    return str;
}

void PhoneBook::displayContacts()
{
    std::cout << std::setw(10) << "Index" << "|"
         << std::setw(10) << "First Name" << "|"
         << std::setw(10) << "Last Name" << "|"
         << std::setw(10) << "Nickname" << "|" << std::endl;
    for (int i = 0; i < contactCount; i++)
    {
        std::cout << std::setw(10) << i << "|"
             << std::setw(10) << trancatString(contacts[i].getFirstName()) << "|"
             << std::setw(10) << trancatString(contacts[i].getLastName())  << "|"
             << std::setw(10) << trancatString(contacts[i].getNickName())  << "|" <<std::endl;
    }
}

void PhoneBook:: displayContactInfo(int idx) const{
    if (idx < 0 || idx >= contactCount || !isdigit(idx)){
        std::cout << "Invalid idx, try again" << std::endl;
        return ;
    }
    std::cout << "First Name: " << contacts[idx].getFirstName() << std::endl;
    std::cout << "Last Name: " << contacts[idx].getLastName() << std::endl;
    std::cout << "Nickname: " << contacts[idx].getNickName() << std::endl;
    std::cout << "Phone Number: " << contacts[idx].getPhoneNumber() << std::endl;
    std::cout << "Darkest Secret: " << contacts[idx].getDarkestSecret() << std::endl;
}

int PhoneBook::getContactCount() const {
    return contactCount;
}