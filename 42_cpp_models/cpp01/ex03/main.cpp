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

/*
int main()
{
    {
        Weapon club = Weapon("crude spiked club");
        HumanA bob("Bob", club);
        bob.attack();
        club.setType("some other type of club");
        bob.attack();
        std::cout << "club adresse: " << &club << std::endl;
        std::cout << "bob adresse: " << &bob << std::endl;

        std::cout << "#########################\n";
    }
    {
        Weapon hh = Weapon("sdf");
        HumanA as("hh", hh);
        HumanA lk("sdfsdf", hh);
        std::cout << "hh adresse: "  << &hh << std::endl;
        std::cout << "hh adresse: "  << &as << std::endl;
        std::cout << "lk adresse: "  << &lk << std::endl;

        std::cout << "#########################\n";


    }
    {
        Weapon club1 = Weapon("crude spiked club");
        HumanB jim("Jim");
        std::cout << "club1 adresse: "  << &club1 << std::endl;
        std::cout << "Jim adresse: "  << &jim << std::endl;

        std::cout << "#########################\n";
    }
    return 0;
}
*/