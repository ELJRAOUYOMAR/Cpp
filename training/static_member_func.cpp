#include <iostream>
using namespace std;


class Player {
private:
    static int player_count; // static date member
public:
    Player() { player_count++; }
    // static member function
    static int get_count() {
        return  player_count;
    }
};

// initilize static variable
int Player::player_count = 1;


int main()
{
    // 1. calling via class Name (standard)
    cout << Player::get_count() << endl;

    // 2. calling via object(works, but less clear)
    Player p;
    cout << p.get_count() << endl;
    return 0;
}