#include "Weapon.hpp"

Weapon::Weapon() : type("")  { }

Weapon::Weapon(const string& type )  : type(type) { }

const string &Weapon::getType() const   {
    return type;
}

Weapon::~Weapon() { }

void Weapon::setType(const string& type)  {
    this->type = type;
}