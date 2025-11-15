#include <iostream>

using namespace std;

// overloaded print functinos
void print(int value) {
    cout << "Integer: " << value << endl;
}

void print(double value) {
    cout << "Double: " << value << endl;
}

void print(const string &value) {
    cout << "String: " << value << endl;
}


void print(int value, unsigned int value2 ) {
    cout << "Integer: " << value << " positive integer " << value2 << endl;
}

int main() {
    print(1337);
    print(1.5);
    print("hello world");
    print(-12, 12);
}


