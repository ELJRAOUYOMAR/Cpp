# C++ 

# Pointer (*) and Address-of (&) in C++ vs C

**in C (what you already know):**

```C
int x = 10;
int* ptr = &x;  // & gets address of x
int value = *ptr; // * dereferences pointer
```

**In C++ - Same uses PLUS new ones:**
## 1. References (&) - New in C++
```C
int x = 10;
int &ref = x;   // & creates a reference(alias) to x

ref = 20;   // changes x to 20 (no * needed)
cout << x;  // 20

// References vc Pointers:
int * ptr = &x; // pointer(C style)
int &ref = x;   // reference(C++ style)

*ptr = 30;  // need * to dereference
ref = 40;   // No * needed, ref is x
```
### Key Differences Between References and Pointers in C++
**Initialization**
- `reference`: Must be initilized when declared and cannot be null
```cpp
int x = 10;
int &ref = x; // must initilize immediatly
//int &ref2; // Error: must be initilized
```
- `pointer`: Can be declared without initilization, can be null
```cpp
int *ptr;           // Valid but uninitialized
int *ptr2 = nullptr; // Null pointer
int *ptr3 = &x;     // Initialized with address
```
**Reassignment**
- `reference`: cannot be reseated(always refers to the same object)
```cpp
int a = 5, int b = 10;
int &ref = a;
ref = b; // changes value of 'a' to 10, doesn't change what ref refers to
```
- `pointer`: Can be ressigned to point to different objects
```cpp
int *ptr = $a;
ptr = &b; // now points to b
```
**Syntax**
- `reference`: Used like the original variable(no special syntax)
```cpp
int &ref = x;
ref = 20; // directly assigns to x
```

- `pointer`: requires dereferencing with `*` operator
```cpp
int *ptr = &x;;
*ptr = 20; // dereference to assign to x
```

**Memory adresse**
- `reference`: Cannot get the adresse of the reference itself(& gives the adresse of the referred object)
```cpp
int &ref = x;
&ref; // return adresse of x, no the reference
```
- `pointer`: Can get the adresse of the pointer variable
```cpp
int *ptr = &x;
&ptr; // adresse of the pointer varibale itself 
```

**Arithmetic**
- `reference`: No arithmetic operation possible
- `pointer`: support arithmetic(increment, decrement, addition...)

**NULL value**
- `reference`: cannot be null, must always refer to a valid object
- `pointer`: can be null(`nullptr`)
**Arrays**
- `reference`: no array of reference
```cpp
// int &ref[10]; // error: cannot create array of references
```
- `pointer`: can have arrays of pointers
```cpp
int *ptrs[10]; 
```

**return from function**
- `referece`: can return refernce for chaining, but dangerous if returning local variables
```cpp
int& getRef(){
    static int x = 10;
    return x; // safe only with static/global
}
```
- `pointer`: similat concers, but nullptr can indicate failure
```cpp
int* getPtr(){
    return nullptr; // can return null to indicate error
}
```
**size**
- `reference`: no adiitional memory(acts as alias)
- `pointer`: takes memory to store the adresse(typically 4 or 8 bytes)

**Indirection Levels**
- `refernce`: only one level of indirection
```cpp
//int &&ref; // this is rvalue reference(c++11), not double reference
```
- `pointer`: multiple levels possible
```cpp
int *ptr; // ptr to ptr
int ***ptr2; // ptr to ptr to ptr
```

**when to use**
Use `references` when:
- You want simpler, safer syntax
- Parameter should never be null
- You don't need to reassign
- Operator overloading

Use `pointers` when:
- You need null as a possible value
- You need to reassign to different objects
- Working with dynamic memory allocation
- Pointer arithmetic is needed
- Interfacing with C code
- Data structures (linked lists, trees)


### 2. Function Parameters
```C
// C style - pass by pointer
void swapC(int* a, int* b) {
    int temp = *a;  // Need *
    *a = *b;        // Need *
    *b = temp;      // Need *
}

// C++ style - pass by reference  
void swapCpp(int& a, int& b) {
    int temp = a;   // No * needed!
    a = b;          // Direct assignment
    b = temp;
}

// Usage:
int x = 5, y = 10;
swapC(&x, &y);      // Need & when calling
swapCpp(x, y);      // No & needed when calling
```

### 3. Member Access

```cpp
struct Point{
    int x, y;
}

Point p = {3, 4};
Point* ptr = &p;
Point& ref = p;

// three ways to access members
p.x = 10;   // direct access
ptr->x = 10;    // pointer access(same as C)
(*ptr).x = 10;  // derefrencing then access(same as C)
ref.x = 10; // reference access(like directt)
```

### 4. Dynamic Memory
```cpp
// C style (still works)
int* arr = (int*)malloc(5 * sizeof(int));
free(arr);

// C++ style (preferred)
int* arr = new int[5];  // new instead of malloc
delete[] arr;           // delete[] instead of free

// Single object
int* ptr = new int(42); // Create int with value 42
delete ptr;             // delete (not delete[])
```

### 5. When to Use What?
```cpp
// Use references when:
void print(const string& text) {  // No copying, can't be null
    cout << text << endl;
}

// Use pointers when:
void process(int* data) {  // Might be null, can change what it points to
    if (data != nullptr) {
        *data = 100;
    }
}

// References can't be:
int& ref;           // ❌ Must be initialized
int& ref = nullptr; // ❌ Can't be null
ref = &other;       // ❌ Can't change what it refers to

// Pointers can be:
int* ptr;           // ✅ Can be uninitialized
int* ptr = nullptr; // ✅ Can be null
ptr = &other;       // ✅ Can change what it points to
```

### 6. Practical Example
```cpp
#include <iostream>
using namespace std;

void demonstratePointerAndReference() {
    int original = 42;
    
    // Pointer way (C style)
    int* ptr = &original;
    cout << "Via pointer: " << *ptr << endl;  // Need *
    *ptr = 100;  // Need * to modify
    
    // Reference way (C++ style)  
    int& ref = original;
    cout << "Via reference: " << ref << endl; // No * needed
    ref = 200;   // No * needed to modify
    
    cout << "Original is now: " << original << endl; // 200
}
```

C++ keeps everything from C (* and &) but adds references (&) as a cleaner, safer alternative to pointers in many situations. You'll still use pointers, but references often make code cleaner and less error-prone.

## Some Usable functions

```Cpp
#include <iostream>
#include <iomanip>
using namespace std;

cout << setw(width) << value;
```
- `width` -> the minimum number of characteres to print.
- if th content is shorter than `width`, it will be padded(by default with spaces).
- if the content is longer, it won't be truncated.

**With `setfill`**
you can change the padding character with With `setfill`

```Cpp
    cout << setfill('-') << setw(10) << 42 << endl; 
```


## Object Oriented Programming(OOP)
There are many resources that cover the main concepts of OOP, such as inheritance and abstraction. Here, we'll focus specifically on some of the lesser-known or more subtle aspects of object-oriented programming.
### `this` pointer
[geeksforgeeks]("https://www.geeksforgeeks.org/cpp/this-pointer-in-c/")
### Default Copy Constructor 
There are four types of constructors in C++: default, parameterized, copy, and move (introduced in C++11). In this section, we will focus on the copy constructor.

A copy constructor in C++ is a special constructor used to create a new object as a copy of an existing object. It takes a reference to an object of the same class as a parameter.
**syntax**
```cpp
ClassName(const ClassName &obj);
```
Example
```cpp
class Point {
public:
    int x, y;
    // Copy constructor
    Point(const Point &p) {
        x = p.x;
        y = p.y;
    }
};

Point p1;
p1.x = 10;
p1.y = 20;
Point p2 = p1; // Calls copy constructor
```
Here, p2 is created as a copy of p1 using the copy constructor. This is useful when you want to duplicate objects with the same state.

**Note**
- If no copy constructor is defined, the compiler provides a default one that performs a shallow copy—fine for basic types but unsuitable for dynamically allocated memory.
- If a class manages pointers or runtime resources, it needs a custom copy constructor; otherwise, deleting one object could accidentally free another’s resources.

you can see this link 
[copy constructor by geeksforgeeks]("https://www.geeksforgeeks.org/cpp/copy-constructor-in-cpp/")


# CPP 42 modules
## cpp00

## cpp01

## cpp02
### Ad-hoc Polymorphism 
Ad-hoc Polymorphism, also known as `fucntion overloading` or `operator overloading`, allows multiple functions or operators to share the same name but differ in their parameter types or numbers of params. the appropriate function is selected at `compile-time` based on the arguments provided.
#### Key Features
- `Compile-time resolution`: The correct function is determined during compilation (static dispatch)
- `Same name, different signatures`: Functions differ by parameter types, number, or order
- `Type-specific behavior`: Each overload can have completely different implementations

# STL(Standard Template Library)
