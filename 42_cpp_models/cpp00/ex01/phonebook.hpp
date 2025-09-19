#ifndef PHONEBOOK_H
# define PHONEBOOK_H


# include <iostream>
# include <iomanip>
# include <string>
# include <unistd.h>
# include "contact.hpp"

using namespace std;

class PhoneBook {
    private:
        Contact contacts[8];
        int contactCount;
        int oldestContactIndex;

    public:
        PhoneBook();
        ~PhoneBook();

        void addContact(const Contact& contact);
        void displayContacts();
        void displayContactInfo(int index) const;
        int getContactCount() const;
};
#endif