#ifndef CONTACT_H
# define CONTACT_H

# include <iostream>
# include <iomanip>
# include <string>
# include <unistd.h>

using namespace std;

class Contact {
    private:
        string  firstName;
        string  lastName;
        string  nickName;
        string  phoneNumber;
        string  darkestSecret;
        int index;
    
    public:
        Contact();
        ~Contact();

        // getters
        string  getFirstNamme() const;
        string  getLastName() const;
        string  getNickName() const;
        string  getPhoneNumber() const;
        string  getDarkestSecret() const;

        // setters
        void  setFirstName(const string& first_name);
        void  setLastName(const string& last_name);
        void  setNickName(const string& nick_name);
        void  setPhoneNumber(const string& phone_number);
        void  setDarkestSecret(const string& darkest_secret);
};

#endif