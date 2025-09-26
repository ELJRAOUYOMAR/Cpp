# include " Zombie.hpp" 

Zombie* newZombie( std::string name )
{
    Zombie *new_zombie = new Zombie;
    if (!new_zombie)
        return (NULL);
    return new_zombie;
}