# include "phonebook.hpp"


PhoneBook::PhoneBook() {
    contactCount = 0;
    oldestContactIndex = 0;
}

PhoneBook::~PhoneBook() {}

void PhoneBook::addContact(const Contact& contact)
{
    if (contactCount < 8) {
        contacts[contactCount] = contact;
        contactCount++;
    }
    else {
        contacts[oldestContactIndex] = contact;
        oldestContactIndex = (oldestContactIndex + 1) % 8;
    }
    // else {
    //     for (int i = 0; i < 7; i++) {
    //         contacts[i] = contacts[i + 1];
    //     }
    //     contacts[7] = contact; // Add new contact at the end
    // }
}

string trancString(const string& str)
{
    if (str.length() > 10)
        return str.substr(0, 9) + ".";
    return str;
}

void PhoneBook::displayContacts()
{
    cout << setw(10) << "Index" << "|"
         << setw(10) << "First Name" << "|"
         << setw(10) << "Last Name" << "|"
         << setw(10) << "Nickname" << "|" << endl;
    for (int i = 0; i < contactCount; i++)
    {
        cout << setw(10) << i << "|"
             << setw(10) << trancString(contacts[i].getFirstName()) << "|"
             << setw(10) << trancString(contacts[i].getLastName())  << "|"
             << setw(10) << trancString(contacts[i].getNickName())  << endl;
    }
}

void PhoneBook:: displayContactInfo(int idx) const{
    if (idx < 0 || idx >= contactCount){
        cout << "Invalid idx" << endl;
        return ;
    }
    cout << "First Name: " << contacts[idx].getFirstName() << endl;
    cout << "Last Name: " << contacts[idx].getLastName() << endl;
    cout << "Nickname: " << contacts[idx].getNickName() << endl;
    cout << "Phone Number: " << contacts[idx].getPhoneNumber() << endl;
    cout << "Darkest Secret: " << contacts[idx].getDarkestSecret() << endl;
}

int PhoneBook::getContactCount() const {
    return contactCount;
}