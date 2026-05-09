#include <iostream>
#include <list>

// can move forwand and backword
// it's a doubly linked list
/*
 containers using bidirectional itarators:
 list, set, map, multiset, multimap
*/
int main() 
{
    std::list<int> lst;

    lst.push_back(10);
    lst.push_back(20);
    lst.push_back(30);

    std::list<int>::iterator it;
    for(it = lst.begin(); it != lst.end(); ++it)
        std::cout << *it << std::endl;

    return 0;
}