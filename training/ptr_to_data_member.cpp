#include <iostream>


class Player{
    public:
        int score;
        std::string str = "hello"; 
};

int main()
{   
    Player p;
    p.score = 42;

    // pointer to data member
    std::string Player::*ptr = &Player::str;

    // access throuh object
    std::cout << p.*ptr << std::endl;   // 42
    return 0;
}