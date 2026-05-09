#include <iostream>
#include <forward_list>

/*
 * forward list is like a singly linked list(cannot --it, i it + 2, it[2])
    struct Node
    {
        int value;
        Node* next;
    };
    increment ->   current = current->next;
    dereference -> return current->value;
 */

int main()
{
    std::forward_list<int> lst;

    lst.push_front(10);
    lst.push_front(20);
    lst.push_front(30);
    lst.push_front(40);

    std::forward_list<int>::iterator it;

    for (it = lst.begin(); it != lst.end(); ++it)
        *it /= 10;

    lst.reverse();  // this reverse the list
    
    for (it = lst.begin(); it != lst.end(); ++it) {
        std::cout << *it << "\t";
    }

    std::cout << std::endl;

}