#include "ClapTrap.hpp"
#include "FragTrap.hpp"
#include "ScavTrap.hpp"

int main() {
    ClapTrap clap1("robot_1");
    clap1.attack("Enemy_1");
    clap1.takeDamage(5);
    clap1.beRepaired(2);

    ClapTrap clap2(clap1);
    clap2.beRepaired(3);

    ClapTrap clap3("robot_3");
    clap3 = clap1;
    clap3.attack("Enemy_2");

    ScavTrap scavtrap1("scavtrap_1");
    scavtrap1.attack("scavtrap 1 Enemy");
    scavtrap1.takeDamage(30);
    scavtrap1.beRepaired(10);
    scavtrap1.guardGate();

    FragTrap fragtrap1("FragTrap_1");
    FragTrap fragtrap2 = fragtrap1; 
    fragtrap2.attack("fragtrap enemy");
    fragtrap2.takeDamage(40);
    fragtrap2.beRepaired(40);
    fragtrap2.highFivesGuys();

    return 0;
}