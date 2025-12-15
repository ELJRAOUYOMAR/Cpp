#include <iostream>


class Zombie {
private:
    std::string name;
public:
    Zombie();    
    ~Zombie();
    Zombie(std::string name);    
    void setName( std::string name);
    void announce( void ) const;

};

Zombie* zombieHorde( int N, std::string name );