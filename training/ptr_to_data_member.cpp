#include <iostream>


struct Player{
    // public:
        int t; // 0
        int score; //4 
        // std::string str = "hello"; 
};

int main()
{   
    Player p;
    p.score = 42;

    // pointer to data member
    int Player::*ptr = &Player::score;

    // access throuh object
    std::cout << p.*ptr << std::endl;   // 42
    return 0;
}

struct 