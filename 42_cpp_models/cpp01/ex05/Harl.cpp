#include "Harl.hpp"

Harl::Harl() {}
Harl::~Harl() {}

void Harl::debug( void ) {
    cout << "[DEBUG]" << endl;
    cout << "I love having extra bacon for my 7XL-double-cheese-triple-pickle-specialketchup burger"
         << ". I really do!" << endl;
}

void Harl::info( void ) {
    cout << "[INFO]" << endl;
    cout << "I cannot believe adding extra bacon costs more money. You didn’t put enough bacon in my burger!"
         << " If you did, I wouldn’t be asking for more!" << endl;
}

void Harl::warning( void ) {
    cout << "[WARNING]" << endl;
    cout << "I think I deserve to have some extra bacon for free. I’ve been coming for years whereas you"
         << " started working here since last month." << endl;
}

void Harl::error( void ) {
    cout << "[ERROR]" << endl;
    cout << "This is unacceptable! I want to speak to the manager now." << endl;
}

void Harl::complain(string level) {
    // Array of Member Function Pointers
    // funcs is an array of pointers to member functions of the Harl class
    // Harl::* means "pointer to a member of Harl
    void (Harl::*funcs[])(void) = {
        &Harl::debug,
        &Harl::info,
        &Harl::warning,
        &Harl::error    
    };
    string levels[] = {"DEBUG", "INFO", "WARNING", "ERROR"};
    for (size_t i = 0; i < levels->sizeof(levels) / sizeof(levels[0]); i++) {
        if (levels[i] == level) {
            (this->*funcs[i])();
            return;
        }
    }
    cout << "[ Probably complaining about insignificant problems ]" << endl;
}