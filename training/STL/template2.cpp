#include <iostream>

using namespace std;

// Defines a generic type named T.
template <typename T> // OR: template <class T>
// class that works with any type T
class Box {
private:
    T value;
public:
    Box(T v): value(v) {}
    
    void setValue(T value) {
        this->value = value;
    }

    T getValue() const {
        return value;
    }
};


int main() {
    // Creates a Box specialized for int.
    Box<int> intBox(20);
    Box<double> doubleBox(3.14);
    Box<string> stringBox("Hello world!");
    
    cout << intBox.getValue() << endl;
    cout << doubleBox.getValue() << endl;
    cout << stringBox.getValue() << endl;

    return 0;
}