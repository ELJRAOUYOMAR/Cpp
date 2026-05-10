#include<iostream>
#include <vector>

/*
 * support arithmetic operations.
 *It can:
 - move forward
 - move backward
 - jump instantly to any position
 - compare positions
 - calculate distances
 *
 *This is the iterator used by:
 - std::arrays -> C++11
 - std::vector
 - std::deque
 - std::string
 - simple arrays
 */

int main()
{
    std::vector<int> vec;

    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);

    std::vector<int>::iterator it = vec.begin();

    std::cout << "first element = " << *it << std::endl;
    std::cout << "second element = " << it[1] << std::endl;
    std::cout << "third element = " << it[2] << " (using index)" << std::endl;
    std::cout << "third element = " << *(it + 2) << " (using arithmetic)" << std::endl;
    

    return 0;
}