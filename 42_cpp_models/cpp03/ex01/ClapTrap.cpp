#include "ClapTrap.hpp"

ClapTrap::ClapTrap(){
    std::cout << "Default constructor called" << std::endl;
}

ClapTrap::ClapTrap(const std::string& name) : _name(name), _hitPoint(10), _energyPoint(10), _attackDamage(0) {
    std::cout << "ClapTrap " << _name << " is constructed" << std::endl;
}

ClapTrap::ClapTrap(const ClapTrap& other) : _name(other._name), _hitPoint(other._hitPoint), _energyPoint(other._energyPoint), _attackDamage(other._attackDamage) {
    std::cout << "ClapTrap " << _name << " has a copy constructd now" << std::endl;    
}


ClapTrap& ClapTrap::operator=(const ClapTrap& other) {
    std::cout << "ClapTrap " << _name <<  " Copy assignment operator called" << std::endl;
    if (&other != this) {
        this->_name = other._name;
        this->_hitPoint = other._hitPoint;
        this->_energyPoint = other._energyPoint;
        this->_attackDamage = other._attackDamage;
    }
    return *this;
}

ClapTrap::~ClapTrap() {
    std::cout << "ClapTrap " << _name  << " is destroyed" << std::endl;
}

// Announces an attack on the target
// Can't attack if no hit points (dead) or no energy points (exhausted)
void ClapTrap::attack(const std::string& target) {
    if (_hitPoint == 0) {
        std::cout << "ClapTrap " << _name << " can't attak because it has no hit point" << std::endl;
        return ; 
    }
    if (_energyPoint == 0) {
        std::cout << "ClapTrap " << _name << " can't attak because it has no energy point" << std::endl;
        return ;
    }
    _energyPoint--;
    std::cout << "ClapTrap " << _name << " attacks " << target 
              << ", causing " << _attackDamage << " points of damage!" << std::endl;
}

// Reduces hit points by the damage amount
// If hit points reach 0, ClapTrap is destroyed
void ClapTrap::takeDamage(unsigned int amount) {
    if (_hitPoint == 0) {
        std::cout << "ClapTrap can't damage because already destroyed" << std::endl;
        return ;
    }
    if (amount >= _hitPoint) {
        _hitPoint = 0;
        std::cout << "ClapTrap " << _name << " takes " << amount << " points of damage and it's destroyed" << std::endl;
    }
    else {
        _hitPoint -= amount;
        std::cout << "ClapTrap " << _name << " takes " << amount
                  << ", the remaining hit points are " << _hitPoint << std::endl;
    }
}

// Restores hit points
// Can't repair if dead or out of energy
void ClapTrap::beRepaired(unsigned int amount) {
    if (_hitPoint == 0) {
        std::cout << "ClapTrap " << _name << " can't be repaired, because it's destroyed" << std::endl;
        return ; 
    }
    if (_energyPoint == 0) {
        std::cout << "ClapTrap " << _name << " can't attak because it has no energy point" << std::endl;
        return ;
    }
    _energyPoint--;
    _hitPoint += amount;
    std::cout << "ClapTrap " << _name << " repaires itself for " << amount
              << " hit point now are " << _hitPoint << std::endl;  
}





