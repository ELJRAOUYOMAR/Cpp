#include <iostream>
#include <stack>


/*
 * std::stack is a container adapter in C++ that provides a: LIFO
 *  [30]  ← top
    [20]
    [10]
    - add on top
    - remove from top
 *
 * stack is NOT a real container itself, it's a container adapter means it wraps another container
 * default underlying container is std::deque
 * Internal Idea:
 template<typename T>
 class stack {
    std::deque<T> c;
 }; 
 *
 * operations:
  - push() -> c.push_back()
  - pop()  -> c.pop_back()
  - top()  -> c.back()
  - size()
 * 
 * No iterators: you can only access using top element
 * st.begin() => does not exists (just top())
*/

int main() {
    std::stack<std::string> st;

    st.push("first");
    st.push("second");
    st.push("third");

    while (!st.empty())
    {
        std::cout << st.top() << std::endl;
        st.pop();
    }

    return 0;
}