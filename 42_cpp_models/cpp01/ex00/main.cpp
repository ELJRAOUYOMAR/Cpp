# include "Zombie.hpp"


int main()
{
    // heap allocation
    Zombie *heapZombie = newZombie("heap zombie");
    heapZombie->announce();
    delete heapZombie; 

    // stack allocation
    randomChump("stack zombie");
    cout << "random chump ended" << endl;
}