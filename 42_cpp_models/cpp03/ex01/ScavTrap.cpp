#include "ScavTrap.hpp"

ScavTrap::ScavTrap()
{
    std::cout << "Default constructor of ScavTrap called" << std::endl;
}

ScavTrap::ScavTrap(const std::string& name) : ClapTrap(name)
{
    _hitPoint = 100;
    _energyPoint = 50;
    _attackDamage = 20;
    std::cout << "ScavTrap " << _name << " is constructed" << std::endl;
}

ScavTrap::ScavTrap(const ScavTrap& other) : ClapTrap(other)
{
    std::cout << "ScavTrap " << _name << " has a copy constructd now" << std::endl;    
}

ScavTrap& ScavTrap::operator=(const ScavTrap& other) {
    std::cout << "ScavTrap " << _name <<  " Copy assignment operator called" << std::endl;
    if (this != &other) {
        ClapTrap::operator=(other);
    }
    return *this;
}

ScavTrap::~ScavTrap() {
    std::cout << "ScavTrap " << _name << " is destroyed" << std::endl;
}

void ScavTrap::attack(const std::string& target) {
    if (_hitPoint == 0) {
        std::cout << "ScavTrap " << _name << " can't attak because it has no hit point" << std::endl;
        return ; 
    }
    if (_energyPoint == 0) {
        std::cout << "ScavTrap " << _name << " can't attak because it has no energy point" << std::endl;
        return ;
    }
    _energyPoint--;
    std::cout << "ScavTrap " << _name << " attacks " << target 
              << ", causing " << _attackDamage << " points of damage!" << std::endl;
}

void ScavTrap::guardGate() {
    std::cout << "ScavTrap" << _name << " is now in Gate keeper mode." << std::endl;
}
