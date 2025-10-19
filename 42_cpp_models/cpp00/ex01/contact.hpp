#ifndef CONTACT_H
# define CONTACT_H

# include <iostream>
# include <iomanip>
# include <string>
# include <unistd.h>


class Contact {
    private:
        std::string  firstName;
        std::string  lastName;
        std::string  nickName;
        std::string  phoneNumber;
        std::string  darkestSecret;
        int index;
    
    public:
        Contact();
        ~Contact();

        // getters
        std::string  getFirstName() const;
        std::string  getLastName() const;
        std::string  getNickName() const;
        std::string  getPhoneNumber() const;
        std::string  getDarkestSecret() const;

        // setters
        void  setFirstName(const std::string& first_name);
        void  setLastName(const std::string& last_name);
        void  setNickName(const std::string& nick_name);
        void  setPhoneNumber(const std::string& phone_number);
        void  setDarkestSecret(const std::string& darkest_secret);
};

#endif