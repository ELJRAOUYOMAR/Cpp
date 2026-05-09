#include <iostream>
#include <iterator>

// output iterator writes data sequentially
/*
You can:
move forward (++it)
write values (*it = value)

You typically cannot:
read values
move backward
*/
int main() 
{
    // the delimiter(", ") is printed after avery assignment
    std::ostream_iterator<int> output(std::cout , ", ");

    // WRITE -> MOVE -> WRITE
    *output = 100;
    ++output;

    *output = 200;
    ++output;

    *output = 300;

    std::cout << std::endl;

    std::ostream_iterator<std::string> str(std::cout, "");

    *str = "hello ";
    ++str;

    *str = "world ";
    ++str;

    *str = "!\n";
}