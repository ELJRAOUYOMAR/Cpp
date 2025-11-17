# include "Harl.hpp"

int main( int ac, char **av )
{
    if (ac != 2)
        return cout << "[ Usage ]: [ ./harlFilter ] [\"level\"]" << endl, 1;
    Harl harl;
    std::string level = av[1];
    if (ac != 2)
        return 1;

    int level_num = -1;
    if (level == "DEBUG") level_num = 0;
    else if (level == "INFO") level_num = 1;
    else if (level == "WARNING") level_num = 2;
    else if (level == "ERROR") level_num = 3;

    switch (level_num) {
        case 0:
            harl.complain("DEBUG");
            harl.complain("INFO");
            harl.complain("WARNING");
            harl.complain("ERROR");
            break;
        case 1:
            harl.complain("INFO");
            harl.complain("WARNING");
            harl.complain("ERROR");
            break;
        case 2:
            harl.complain("WARNING");
            harl.complain("ERROR");
            break;
        case 3:
            harl.complain("ERROR");
            break;
        default:
            harl.complain("UNKNOWN");
            break;
    }
    return 0;
}