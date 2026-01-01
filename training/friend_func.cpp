#include <iostream>

using namespace std;
/*
 * Normally, private members of a class can only be 
 * accessed using public methods like getters and setters
 * But in some cases, you can use a special function called 
 * a friend function to access them directly.
 * A friend function is not a member of the class,
 * but it is allowed to access the class's private data:
 */


class Person {
private:
    int age;
    // declare friend function
    friend void displayAge(Person person);
public:
    Person(int age) {
        this->age = age;
    }
};

void displayAge(Person person) {
    cout << "Age: " << person.age << endl;
}

int main()  {
    Person person(20);
    displayAge(person);
    return 0;
}