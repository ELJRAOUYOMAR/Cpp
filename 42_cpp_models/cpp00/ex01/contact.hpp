#ifndef CONTACT_H
# define CONTACT_H

# include "header.hpp"

class Contact {
    private:
        string  firstName;
        string  lastName;
        string  nickName;
        string  phoneNumber;
        string  darkestSecret;
    
    public:
        Contact();
        // ~Contact();

        // getters
        string  get_firstname;
        string  get_lastname;
        string  get_nickname;
        string  get_phonenumber;
        string  get_darkestsecret;

        // setters
        string  set_firstname;
        string  set_lastname;
        string  set_nickname;
        string  set_phonenumber;
        string  set_darkestsecret;
};

#endif