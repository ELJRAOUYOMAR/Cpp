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
public:
    char *data; 
    String(const char* str) {
        data = new char[strlen(str) + 1];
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
    String(const String& other) {
        data = new char[strlen(other.data) + 1];
        strcpy(data, other.data);
    }

    // Safe method to modify data
    void setData(const char* str) {
        delete[] data;
        data = new char[strlen(str) + 1];
        strcpy(data, str);
    }
};

int main()
{
    String s1("hello");
    String s2 = s1; // default copy constructor → shallow copy

    // Both s1.data and s2.data point to the same memory
    s1.show();
    
    s2.show();

    cout << "################\n";

    // Using setData() is safe - deep copy means s1 and s2 have separate data
    s2.setData("hi");
    cout << "After setData:\n";
    s1.show();
    s2.show();
    // When main ends:
    // s1 and s2 destructors each delete their own separate memory → no crash!
    return 0;
}


