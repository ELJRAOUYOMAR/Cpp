#include <iostream>

/*
dynamic_cast: This is the safe, runtime-checked cast. It uses RTTI (Run-Time Type Information).
✅ When to use it:
- Downcasting (Base → Derived) when you are not sure of the actual type
- Polymorphic classes (must have at least one virtual function)
Behavior:
- If cast is valid → returns pointer
- If invalid → returns NULL (for pointers) or throws exception (for references)
*/

class Base {
public:
    virtual ~Base() {}
};

class Derived : public Base {
public:
    void hello() { std::cout << "Hello" << std::endl; }
};

int main()
{
    Base *b = new Base();

    Derived *d = dynamic_cast<Derived*>(b);

    if (d)
        d->hello();
    else
        std::cout << "cast failed" << std::endl;
    return 0;
}