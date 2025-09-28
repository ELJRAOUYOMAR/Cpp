// Weapon.hpp
#ifndef WEAPON_HPP
#define WEAPON_HPP

#include <iostream>
#include <string>

using namespace std;

class Weapon {
    private:
        string type;
    public:
        Weapon();
        Weapon(const string& type);
        ~Weapon();
        const string& getType() const;
        void setType(const string& type);
};

#endif

// Weapon.cpp
#include "Weapon.hpp"

Weapon::Weapon() : type("") { }

Weapon::Weapon(const string& type) : type(type) { }

const string& Weapon::getType() const {
    return type;
}

Weapon::~Weapon() { }

void Weapon::setType(const string& type) {
    this->type = type;
}

// HumanA.hpp
#ifndef HUMAN_A_HPP
#define HUMAN_A_HPP

#include "Weapon.hpp"
#include <string>

class HumanA {
    private:
        string name;
        Weapon& weapon;  // Reference, not pointer
    public:
        ~HumanA();
        HumanA(const string& name, Weapon& weapon);
        void attack();
};

#endif

// HumanA.cpp
#include "HumanA.hpp"
#include <iostream>

HumanA::~HumanA() { }

HumanA::HumanA(const string& name, Weapon& weapon) : name(name), weapon(weapon) { }

void HumanA::attack() {
    cout << this->name << " attacks with their " << this->weapon.getType() << endl;
}

// HumanB.hpp
#ifndef HUMANB_HPP
#define HUMANB_HPP

#include <string>
#include "Weapon.hpp"

class HumanB {
private:
    std::string name;
    Weapon* weapon;

public:
    HumanB(const std::string& name);
    ~HumanB();
    
    void setWeapon(Weapon& weapon);
    void attack();
};

#endif

// HumanB.cpp
#include "HumanB.hpp"
#include <iostream>

HumanB::HumanB(const std::string& name) : name(name), weapon(NULL) {
}

HumanB::~HumanB() {
}

void HumanB::setWeapon(Weapon& weapon) {
    this->weapon = &weapon;
}

void HumanB::attack() {
    if (this->weapon) {
        std::cout << this->name << " attacks with their " << this->weapon->getType() << std::endl;
    } else {
        std::cout << this->name << " has no weapon to attack with" << std::endl;
    }
}

// main.cpp
#include "Weapon.hpp"
#include "HumanA.hpp"
#include "HumanB.hpp"

int main()
{
    {
        Weapon club = Weapon("crude spiked club");
        HumanA bob("Bob", club);
        bob.attack();
        club.setType("some other type of club");
        bob.attack();
    }
    {
        Weapon club = Weapon("crude spiked club");
        HumanB jim("Jim");
        jim.setWeapon(club);
        jim.attack();
        club.setType("some other type of club");
        jim.attack();
    }
    return 0;
}