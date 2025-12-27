#include <iostream>

using namespace std;

class Animal {
public:
    virtual void speak() {
        cout << "Animal makes a sound" << endl;
    }
    // we can write 
    virtual void speak() = 0; // this will skip this member fucntion because it's virtual

};

class Dog: public Animal {
public:
    void speak() override {
        cout << "Dog barks" << endl;
    }
};

int main()
{
    Animal *animal = new Dog();
    animal->speak();

    // If speak() were not virtual, the output would be:
    // Animal makes a sound
    
    delete animal;
    return 0;
}