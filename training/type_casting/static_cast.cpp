#include <iostream>

/*
static_cast: This is the fast, compile-time cast. The compiler trusts you.
✅ When to use it:
- Converting between related types (e.g., base ↔ derived when you’re sure)
- Numeric conversions (int → double, etc.)
- Removing void* ambiguity
⚠️ Important:
- No runtime checking
- If you’re wrong → undefined behavior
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
    Base* b = new Base();
    // Base* b = new Derived();

    // Derived* d = (Derived* )b;
    
    // this is danguerous
    Derived* d = static_cast<Derived*>(b);  // no check
    
    // If b was NOT actually pointing to a Derived, this would compile… and potentially crash at runtime.
    d->hello(); // works only if b really points to derived

    delete b;
    return 0;
}