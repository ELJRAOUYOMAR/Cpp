# include "contact.hpp"

// Constructor
Contact:: Contact()
{
    firstName = "";
    lastName = "";
    nickName = "";
    phoneNumber = "";
    darkestSecret = "";
}

Contact:: ~Contact() {}

// gettters
string Contact:: getFirstName() const
{
    return firstName;
}

string Contact:: getLastName() const
{
    return lastName;
}

string Contact:: getNickName() const
{
    return nickName;
}    

string Contact:: getPhoneNumber() const
{
    return phoneNumber;
}

string Contact:: getDarkestSecret() const
{
    return darkestSecret;
}

// setters 
void Contact:: setFirstName(const string& firstName)
{
    this->firstName = firstName;
}

void Contact:: setLastName(const string& lastName)
{
    this->lastName = lastName;
}

void Contact:: setNickName(const string& nickName)
{
    this->nickName = nickName;
}

void Contact:: setPhoneNumber(const string& phoneNumber)
{
    this->phoneNumber = phoneNumber;
}

void Contact:: setDarkestSecret(const string& darkestSecret)
{
    this->darkestSecret = darkestSecret;
}

