#include "FragTrap.hpp"

FragTrap::FragTrap() {
    std::cout << "Defualt constructor of FragTrap is called" << std::endl;
}

FragTrap::FragTrap(const std::string& name) : ClapTrap(name) {
    _hitPoint = 100;
    _energyPoint = 100;
    _attackDamage = 30;
    std::cout << "FragTrap " << _name << "is constructed" << std::endl;
}

FragTrap::FragTrap(const FragTrap& other) : ClapTrap(other) {
       std::cout << "FragTrap " << _name << " has a copy constructd now" << std::endl;    
}

FragTrap& FragTrap::operator=(const FragTrap& other) {
    if (this != &other) {
        ClapTrap::operator=(other);
    }
    return *this;
}

FragTrap::~FragTrap() {
    std::cout << "FragTrap " << _name << " is destroyed" << std::endl;
}

void FragTrap::attack(const std::string& target) {
    if (_hitPoint == 0) {
        std::cout << "FragTrap " << _name << " can't attak because it has no hit point" << std::endl;
        return ; 
    }
    if (_energyPoint == 0) {
        std::cout << "FragTrap " << _name << " can't attak because it has no energy point" << std::endl;
        return ;
    }
    _energyPoint--;
    std::cout << "FragTrap " << _name << " attacks " << target 
              << ", causing " << _attackDamage << " points of damage!" << std::endl;
}

void FragTrap::highFivesGuys(void) {
    std::cout << "FragTrap " << _name << " is requesting a positive high-five." << std::endl;
}