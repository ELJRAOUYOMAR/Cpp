# include <iostream>
# include <cstring>
using namespace std;

/*
 * -What happens
 * -The default copy constructor copies only the pointer value (data), not the memory it points to.
 * -Now s1.data and s2.data point to the same address.
 * -When one object is destroyed, the other is left with a dangling pointer, leading to a double free or crash.
 * to solve this use a deep copy constructor
 * String(const String& other) {
    data = new char[strlen(other.data) + 1];
    strcpy(data, other.data);
}
 */
class String {
    char *data;
public:
    String(const char* str) {
        data = "hh";
        strcpy(data, str);
    }
    // No user-defined copy constructor, compiler generates a shallow copy

    ~String() {
        cout << "Destructor called" << endl;
        delete[] data;
    }

    void show() const {
        cout << data << endl;
    }

    // the solution
    // String(const String& other) {
    //     data = new char[strlen(other.data) + 1];
    //     strcpy(data, other.data);
    // }
};

int main()
{
    String s1("hello");
    String s2 = s1; // default copy constructor → shallow copy

    // Both s1.data and s2.data point to the same memory
    s1.show();
    s2.show();

    // When main ends:
    // s2 destructor deletes data
    // then s1 destructor tries to delete the same memory again → dangling pointer & crash
    return 0;
}


