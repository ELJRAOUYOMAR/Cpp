#include <iostream>

using namespace std;

class   MyClass {
private:
    int* data;
    size_t size;
public:
    // 1. Default Constructor
    MyClass() : data(nullptr), size(0) {
        cout << "default constructor called" << endl;
    }

    // Parameterized constructor (optional, but common)
    MyClass(size_t n) : data(new int[n]), size(n) {
        cout << "Parameterized constructor Called" << endl;
        for (size_t i = 0; i < size; ++i)
            data[i] = 0;
    }

    // 2. Copy Constructor
    MyClass(const MyClass& other) : data(nullptr), size(0) {
        cout << "Copy constructor called" << endl;
        if (other.size > 0)
        {
            size = other.size;
            data = new int[size];
            for (size_t i = 0; i < size; ++i)
                data[i] = other.data[i];
        }
    }

    // 3. copy assignmen operator
    MyClass& operator=(const MyClass& other) {
        cout << "copy assignment operator called" << endl;
        // check for self-assignment
        if (this == &other) {
            return *this;
        }
        // free existing ressources
        delete[] data;
        // copy from other 
        size = other.size;
        if (size > 0) {
            data = new int[size];
            for (size_t i = 0; i < size; ++i)
                data[i] = other.data[i];
        }
        else 
            data = nullptr;
    return *this;
    }

    // 4. Destructor
    ~MyClass() {
        cout << "Destructor called" << endl;
        delete[] data;
    }

    void setValue(size_t idx, int value) {
        if (idx < size)
            data[idx] = value;
    }

    int getCalue(size_t idx) const {
        return (index < size) ? data[idx] : 0;
    }

};


int main()
{
    
    return 0;
}