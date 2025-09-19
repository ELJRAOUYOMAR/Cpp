#include "phonebook.hpp"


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