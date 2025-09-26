#ifndef ZOMBIE_h
#define ZOMBIE_h

#include <iostream>

using namespace std;

class Zombie {
    private:
        string name;
    public:
        Zombie(string name);
        Zombie();
        ~Zombie();
        void announce( void );
};


Zombie* newZombie(std::string name);
void randomChump(std::string name);

#endif