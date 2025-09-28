# ifndef Weapon_HPP
# define Weapon_HPP

# include <iostream>

using namespace std;

class Weapon {
    private:
        string type;
    public:
        Weapon();
        Weapon(const string& type );
        ~Weapon();
        const string& getType() const;
        void setType( const string &type );
};

#endif