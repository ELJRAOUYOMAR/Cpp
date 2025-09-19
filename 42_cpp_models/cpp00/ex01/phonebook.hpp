#ifndef PHONEBOOK_H
# define PHONEBOOK_H

# include "header.hpp"
# include "contact.hpp"
# include "phonebook.hpp"

class PhoneBook {
    private:
        Contact contacts[8];
        int contactCount;
        int oldestContactIndex;

    public:
        PhoneBook();
        ~PhoneBook();

        void addContact(const Contact& contact);
};

#endif