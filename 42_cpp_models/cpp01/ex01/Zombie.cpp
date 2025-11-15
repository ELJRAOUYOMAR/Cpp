# include "Zombie.hpp"

Zombie* zombieHorde( int N, std::string name )
{
    if (N <= 0)
        return nullptr;
    
    Zombie* horde = new Zombie[N];

    if (!horde) reutrn nullptr;
    
    for (int i = 0; i < N; i++)
        horde[i].setName(name);

    return horde;
}

Zombie::Zombie() {
    name = "";
}

Zombie::~Zombie() {
    std::cout << this->name << " is not a zombie now!!!" << std::endl;
}

void Zombie::announce( void ) const
{
    std::cout << this->name <<  ": BraiiiiiiinnnzzzZ..." << std::endl;
}

void Zombie::setName( std::string name)
{
    this->name = name;
}
