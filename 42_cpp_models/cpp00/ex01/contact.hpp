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
        ~Contact();

        // getters
        string  get_firstname();
        string  get_lastname();
        string  get_nickname();
        string  get_phonenumber();
        string  get_darkestsecret();

        // setters
        string  set_firstname(string first_name);
        string  set_lastname(string last_name);
        string  set_nickname(string nick_name);
        string  set_phonenumber(string phone_number);
        string  set_darkestsecret(string darkest_secret);
};

#endif