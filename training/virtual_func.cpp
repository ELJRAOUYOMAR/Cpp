#include <iostream>

using namespace std;

class Animal {
public:
    virtual void speak() {
        cout << "Animal makes a sound" << endl;
    }
    virtual void say_9o9o() {
        cout << "let chicken say something new" << endl;
    }
    // // we can write 
    // virtual void speak()
    // {
    //     cout << "anumal speak" << endl;
    // }
};

class Dog: private Animal {
public:
    void speak() override {
        cout << "Dog barks" << endl;
    }
};

class Chicken : protected Dog {
public:
    void speak() override {
        cout << "chicken" << endl;
    }

    void say_9o9o()  override{
        cout << "9o 9o 9o 90" << endl;
    }

};

int main()
{
    Chicken chicken;
    chicken.speak();
    chicken.say_9o9o();
    return 0;
}