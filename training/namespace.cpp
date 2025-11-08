#include <iostream>


/*
 * Namespace is like a special container or a label that holds a group
  of names - like variables, functions, or classes - to avoid confusion when we
 have the same name used in different parts of the program.
 * link: https://www.geeksforgeeks.org/cpp/namespace-in-c/
*/
namespace scope {
    void just_hello() {
        std::cout << "Hello world!" << std::endl;
    }
    // nested namespace
    namespace nested_scope {
        void nested() {
            std::cout << "hello form the nested scope" << std::endl;
        }
    }
}

// extensing namespace: adding more features (like functions, variables, or classes) to an existing namespace.
namespace std {
    void func() {
        cout << "msg from the extended std library" << std::endl;
    }
}


// using namespace scope; // we can use this
using scope::just_hello;    // also this

// creating an alias for namespace
namespace al = std;
int main()
{

    just_hello();
    scope::nested_scope::nested();
    std::func();
    // using the alias(al) of std
    al:: cout << al::abs(12.2) << al::endl;
}