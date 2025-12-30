#include "ClapTrap.hpp"


int main() {
    ClapTrap clap1("robot_1");
    clap1.attack("Enemy_1");
    clap1.takeDamage(15);
    clap1.beRepaired(2);

    ClapTrap clap2(clap1);
    clap2.beRepaired(3);

    ClapTrap clap3("robot_3");
    clap3 = clap1;
    clap3.attack("Enemy_2");
    
    return 0;
}