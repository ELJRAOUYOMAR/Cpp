# include " Zombie.hpp"

Zombie::Zombie( string name)
{
    this->name = name;
}

Zombie::Zombie() {
    name = "";
}

Zombie::~Zombie() {
    cout << this->name << "is destroyed." << endl;
}

void Zombie::announce( void )
{
    cout << this->name <<  "BraiiiiiiinnnzzzZ..." << endl;
}