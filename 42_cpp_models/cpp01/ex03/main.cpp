# include "Weapon.hpp"
# include "HumanA.hpp"
# include "HumanB.hpp"


/* 
 * Use reference if an object must always exist.
 * Use pointer if an object is optional or set later.
*/
int main()
{
    {
        Weapon club = Weapon("crude spiked club");
        HumanA bob("Bob", club);
        bob.attack();
        club.setType("some other type of club");
        bob.attack();
    }
    {
        Weapon club = Weapon("crude spiked club");
        HumanB jim("Jim");
        jim.setWeapon(club);
        jim.attack();
        club.setType("some other type of club");
        jim.attack();
    }
    return 0;
}