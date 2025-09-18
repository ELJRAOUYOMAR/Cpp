# include "contact.hpp"

// gettters
string Contact:: get_firstname()
{
    return firstName;
}

string Contact:: get_lastname()
{
    return lastName;
}

string Contact:: get_nickname()
{
    return nickName;
}    

string Contact:: get_phonenumber()
{
    return phoneNumber;
}

string Contact:: get_darkestsecret()
{
    return darkestSecret;
}

// setters 
string Contact:: set_firstname(string first_name)
{
    firstName = first_name;
}

string Contact:: set_lastname(string last_name)
{
    lastName = last_name;
}

string Contact:: set_nickname(string nick_name)
{
    nickName = nick_name;
}

string Contact:: set_phonenumber(string phoneNumber)
{
    phoneNumber = phoneNumber;
}

string Contact:: set_darkestsecret(string darkestSecret)
{
    darkestSecret = darkestSecret;
}

