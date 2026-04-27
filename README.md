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
```C++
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
`this` == pointer to the current object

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

### allocation and free in c++(new & delete)
`new` is an operator that performs two things:
**1. allocates memory**(usually from the heap/ free store)
**2. constructs an object** in that memory(calls the constructor)
**simple example**
```c++
int *p = new int(42);
```
what happens internally:
1. enough memory for an `int` is allocated
2. the `int` is initialized with value `42`
3. the adresse is returned and stored in `p`
Equivalent low-level idea:
```c++
void *raw = operator new(sizeof(int));
int *p = static_cast<int *>(raw);
*p = 42; // constructor / initialization
```

**what `delete` does in c++
`delete` also performs two things:
**1. Destroys the object**(calls the destructor)
**2. releases the memory** back to the free store
```c++
delete p
```
**internally**
1. calls p->~int()(no-op for int)
2. calls `operator delete(p)` 

`no-op` means `no operation`, it means nothing actually happens, so when we said `p->~int()`(no-op for int), that's mean
- the destructor call exists conceptually
- but for `int`, it does nothing
 
### pointer to members

A *pointer to member* is a special type of pointer in c++. unlike a standard pointer that points to a specific memory adress(like a specific integer in memory), a pointer to member points to a *specific member of a class structure*.
It does not point to an object instance. instead, it acts like an *offset* or an *index* within the class layout.
Think of a regular pointer as an address to a specific house. A *pointer to a member* is more like an offset or a "blueprint" instruction—it says, "once you arrive at a house, go to the second bedroom."

#### *. Pointer to Data Members:* 

It stores the *byte offset* of that member relative to the start of the object. This offset is the same for every instance of the class.simply. a pointer to data member stores the relative position of a member within any abject of that class.

*syntax*

- Declaration: `Data_Type Class_Name::*Pointer_Name`;
- Assignment: `Pointer_Name = &Class_Name::Member_Name`;
- Accessing: Use the `.*` operator (for objects) or `->*` operator (for pointers to objects).

the *offset* is the number of bytes you have to skip from the very beginning of an object to find a specific piece of data inside it. when you create a class, the compiler arranges the data members one after another in memory, each member lives at a specific *distance* from the start.
*Example:*
```c++
struct MixedData {
    char   a;  // 1 byte
    double b;  // 8 bytes
    int    c;  // 4 bytes
};
```
| Member     | Size (bytes) | Offset (bytes) | Explanation |
|------------|--------------|----------------|-------------|
| `char a`   | 1            | 0              | Always starts at the beginning of the structure. |
| *(padding)* | 7            | —              | The compiler inserts 7 bytes so the `double` can start at an address divisible by 8. |
| `double b` | 8            | 8              | Starts at offset 8, which is the next 8-byte boundary required for `double`. |
| `int c`    | 4            | 16             | Starts at offset 16. This is divisible by 4, satisfying `int` alignment. |
| *(padding)* | 4            | —              | Added at the end so the total struct size is a multiple of 8 (total size = 24 bytes). |

you can use the `offsetof` macro from `<cstddef>` to prove this. this macro return exactly what a *pointer to data member* stores internally
```c++
#include <iostream>
#include <cstddef> // Required for offsetof

struct MixedData {
    char a;
    double b;
    int c;
};

int main() {
    std::cout << "Offset of a: " << offsetof(MixedData, a) << " bytes\n"; // 0
    std::cout << "Offset of b: " << offsetof(MixedData, b) << " bytes\n"; // 8
    std::cout << "Offset of c: " << offsetof(MixedData, c) << " bytes\n"; // 16
    
    std::cout << "Total Size: "  << sizeof(MixedData) << " bytes\n";      // 24
    return 0;
}
```

*Remember: Paking your data*

if you change the order of variables, you can actually change the offsets ad save memory
if we move the `double` to the top:
```c++
struct Optimized {
    double b; // Offset 0
    int    c; // Offset 8
    char   a; // Offset 12
}; // Total size: 16 bytes (instead of 24!)
```

by putting the largest items first, you reduce the amount  of *padding* the compiler has to insert.

*why all of this matters for pointer to members*
imagine we have this struct
```cpp
class Player {
public:
    int id;      // 4 bytes
    int health;  // 4 bytes
    int score;   // 4 bytes
};
```
if the computer places a `Player` object at memory adress 1000, here is how the data is laid out:
| Member  | Memory Address | Distance from Start (Offset)  |
|---------|----------------|-------------------------------|
| `id`    | 1000           | 0 bytes                       |
| `health`| 1004           | 4 bytes                       |
| `score` | 1008           | 8 bytes                       |

when you write `int Player::*ptr = &Player::score;`, the variable `ptr` doesn't know about adress 1000, it only knows the number 8.

*how the `.*` operator uses the offset*
when you actually use the pointer with an object:
```c++
Player p1;            // Suppose p1 is at address 2000
int Player::*ptr = &Player::score; // ptr holds the offset "8"

std::cout << p1.*ptr;
```
*behind the scenes, the computer does this math:*
1. find the start of `p1`(adress 2000).
2. look at `ptr` to see the offset(8 bytes).
3. add them together: 2000 + 8 = 2008
4. Go to adresse 2008 and read the integer there.



#### *. Pointer to Member function:* 
It stores the actual adress of the function(for non-virtual functions) or an index into the virtual table(for virtual functions). However, to call it, you must bind it to a specific object(to privide the `this` pointer).

*syntax*
- *Declaration*: `Return_type (Class_Name::*Pointer_Name)(Arguments);`
- *Assignment*: `Pointer_Name = &Class_Name::Function_Name;`
```c++
class Robot {
public:
    void move() { std::cout << "Moving!"; }
};

int main() {
    // Declare and assign
    void (Robot::*funcPtr)() = &Robot::move;

    Robot myBot;
    // Call using the .* operator
    (myBot.*funcPtr)(); 
}
```
*Note*: The parentheses around `(myBot.*funcPtr)` are mandatory because the function call operator `()` has higher precedence than the `.*` operator.

*The key difference: the `this` pointer*
- regular function: `void hello()` -> just code in memory
- member function: `void Player::run()` -> actually looks like `void run(Player* this)`
because of this, you can't use a normal function pointer to point to a member function. you need a pointer that knows it must be combines with an object provide that `this` pointer.
```c++
class Machine {
public:
    void start() { std::cout << "Starting...\n"; }
    void stop()  { std::cout << "Stopping...\n"; }
};

int main() {
    // 1. Declare a pointer to a member function of Machine
    // that returns void and takes no arguments.
    void (Machine::*action)();

    // 2. Point it to the start function
    action = &Machine::start;

    Machine myMachine;

    // 3. Call it! (The parentheses around (myMachine.*action) are required)
    (myMachine.*action)(); 

    // 4. Point it to something else
    action = &Machine::stop;
    (myMachine.*action)();
}
```
*what is actually inside the pointer*
if a data member pointer is an offset, the member function pointer is usually a small structure(often 16 bytes on 64-bit systems) containing:
1. *function adresse*: the memory adresse of the code.
2. *virtual table offset*: if the function is `virtual`, it doesn't store a direct adresse. instead, it stores an index into the `vtable`(a list of virtual functions) so that c++ polymorphis still works.



#### *Quick Comparaison*

| Feature | Standard Pointer (`T*`) | Pointer to Data Member (`T Class::*`) | Pointer to Member Function (`R (Class::*)(Args...)`) |
|-------|------------------------|--------------------------------------|-----------------------------------------------------|
| **Points to** | Absolute memory address of an object | Offset of a data member within a class | Function address or v-table index |
| **Needs object?** | No | Yes (to access the member) | Yes (to call the method) |
| **Access / Call operator** | `*` or `->` | `.*` or `->*` | `.*` or `->*` |




## cpp02

### Fixed point numbers Vs Floating point numbers

- [Fixed point numbers(youtube channel)](https://www.youtube.com/watch?v=QFlbvSeBkwY&list=PLTd6ceoshprcpen2Jvs_JiuvWvqIAkzea&index=4)

- [Flaoting point numbers(youtube channel)](https://www.youtube.com/watch?v=L8OYx1I8qNg)

- [A Tutorial on Data Representation
Integers, Floating-point Numbers, and Characters](https://www3.ntu.edu.sg/home/ehchua/programming/java/datarepresentation.html)

1. Fixed-Point numbers
in fixed-point, a specific number of buts are reserved for the integer part and a specific number for the fractional part. The "decimal point" is always in the same place.
**- Structure:** `[Integer bits] . [Fractional Bits]`
**- Exampple:** if we use 8bits and decide the point is in the middle(4.4 format), the number 5.25 is stored as the integer `84`($5 \times 2^4 + 0.25 \times 2^4$). 

2. Floating-point numbers
Floating-point uses a formula similar to scientific notation to represent numbers. the decimal point "floats" depending on the magnitude of the number.
- Structure: `[Sign] [Exponent] [Mantissa]`
- Formula: $\text{Value} = \text{Sign} \times \text{Mantissa} \times 2^{\text{Exponent}}$
- Example: The number **0.00525** and **525,000** can both be represented using the same number of bits because the exponent adjusts the scale.

The reason both numbers can use the same number of bits is that they share the same "significant digits" (the **mantissa**); only their "scale" (the **exponent**) is different.

**Scientific Notation Analogy**
to understand the example, let's look at $0.00525$ and $525,000$ in base-10 scientific notation:
| Number   | Scientific Notation | Mantissa | Exponent |
|----------|---------------------|----------|----------|
| 0.00525  | 5.25 × 10⁻³          | 5.25     | −3       |
| 525,000  | 5.25 × 10⁵           | 5.25     | +5       |

In both cases, the computer only needs to store the digits 525. The "size" of the number is handled entirely by changing the exponent.

in a computer, a `float` typically uses **32 bits**.
- 23 bits are reserved for the mantissa.
- 8 bits are reserved for the exponent. 

Because $0.00525$ and $525,000$ have the same core digits ($525$), they use the exact same 23 bits in the mantissa section. The only difference in their 32-bit string is the value stored in the 8-bit exponent section.
| Feature     | Fixed-Point                                                                 | Floating-Point                                                                 |
|-------------|------------------------------------------------------------------------------|--------------------------------------------------------------------------------|
| Range       | Limited. Best for numbers within a known, small scale.                       | Enormous. Can represent atoms-to-galaxies distances.                           |
| Precision   | Constant absolute error. The gap between numbers is always the same.         | Constant relative error. Precision is high for small numbers and low for huge ones. |
| Complexity  | Simple. Uses standard integer hardware (ALU).                                | Complex. Requires a dedicated Floating Point Unit (FPU).                      |
| Speed       | Faster on low-end hardware (microcontrollers).                               | Faster on modern PCs / gamer GPUs with dedicated FPUs.                        |
| Use Case    | Money (cents), Embedded systems, Digital Signal Processing (DSP).            | Scientific simulations, 3D graphics, General-purpose computing.               |

**Fixed-point in memory**
in fixed-point, memory is treated just like an integer, but we "pretend" a decimal point exists at a specific bit position, this position is hard-coded by the programmer and never moves.

**Example: Q16.16 Format (32-bit total)**
- *16 bits* for the whole number (Integer part).
- *16 bits* for the decimal part (Fractional part).

**How it looks in bits for the number 5.5:**
- **Integer part(5)**: `00000000 00000101`
- **Fractional part(0.5)**: `10000000 00000000` (since s^-1 = 0.5)
- **Final stored binary**: `00000000 00000101.10000000 00000000`

**Note**: the computer doesn't actually store a "point" character. it just performs math as if the number were $5.5 \times 2^{16} = 360448$ and shifts it back later.

**Floating-Point Memory Layout (IEEE 754)**
the floating point as we have seen, stored in memory of three section(sign, exponent and the manstissa) `0 10000001 01100000000000000000000`

**ALU Vs FPU**

In computer architecture, the ALU(arithmetic logic unit) and the fpu(floating point unit) are the two "math engines  of a processeur. while they both fo math, they are built with built with entirely different "circuity" to handle fixed-point versus floating-point numbers.
| Feature               | ALU (Fixed-Point)                              | FPU (Floating-Point)                                  |
|-----------------------|-----------------------------------------------|-------------------------------------------------------|
| Input Type            | Simple integers                               | Sign, Exponent, Mantissa                              |
| Logic Step            | One-step (Add/Sub)                            | Multi-step (Align → Add → Normalize)                  |
| Energy Use            | Low (very efficient)                          | High (complex circuitry uses more power)              |
| Precision             | You control it via bit-shifting               | Hardware-controlled via IEEE rules                    |
| Transcendental Math   | Not supported (sin/cos require software)      | Often has hardware support (e.g., square root, trig)  |


### Orthodox Canonical Form
it defines a set of member functions that must be implemented if your class handles ressources like dynamic memory, file handles, or network sockets.

**Why we need it**
the primary reason is **ressource managment**, By defalt, the c++ compiler generates these functions for you, however, the compler-generated versions perform a **shallow copy**.
**the problem: shallow copy**
if the class contains a pointer to memory on the heap, the default copy constructor just copies the momery adress(the pointer), not the data itself.
this lead to two major disasters:
- **dagling pointers**: if one object is destroyed, its destructor frees the memory, the other objecy now points to garbage memory  
- **Double Free**: When the second object is destroyed, it tries to free the same memory address again, causing a program crash. 

**The Solution: Deep Copy**
Implementing the Orthodox Canonical Form allows you to perform a deep copy, where you allocate new memory for the destination object and copy the actual content over.
```c++
class MyString {
private:
    char* data;
public:
    // 1. Default Constructor
    MyString() : data(nullptr) {}

    // 2. Destructor (Cleanup)
    ~MyString() {
        delete[] data;
    }

    // 3. Copy Constructor (Deep Copy)
    MyString(const MyString& other) {
        data = new char[strlen(other.data) + 1];
        strcpy(data, other.data);
    }

    // 4. Copy Assignment Operator
    MyString& operator=(const MyString& other) {
        if (this != &other) { // Self-assignment check
            delete[] data;    // Free old memory
            data = new char[strlen(other.data) + 1];
            strcpy(data, other.data);
        }
        return *this;
    }
};
```


#### Assignment operator( operator= )
It is a member function used to copy or move values from one object to an already existing object.

**1. Copy Assignment Operator**

The copy assignment operator is used to replace the data of an existing object with that of another object of the same class.
- **Syntax**: `ClassName& operator=(const ClassName& other)`.
- **Return Value*:* It should return a reference to the current object (`*this`) to allow for assignment chaining (e.g., `a = b = c`).
- *Deep Copy*: Overloading is necessary when your class uses dynamic memory (pointers). The default compiler-provided version only performs a "shallow copy," which can lead to memory leaks or double-free errors. 

2. Move Assignment Operator(c++11 and newer)
Introduced in 2011, this operator transfers ownership of resources (like memory) from a temporary object to an existing one, avoiding expensive copies.
- **Syntax**: `ClassName& operator=(ClassName&& other)`.
- **Process**: It typically "steals" the resources from the source object and leaves the source in a valid but indeterminate state (e.g., setting its pointer to nullptr). 

3. Implementation Best Practice

When overloading `operator=`, follow these essentiel steps to ensure reliability:
- **Check for Self-Assignment**: Always verify if the object is being assigned to itself (e.g., `a = a`) by comparing addresses: `if (this == &other) return *this;`.
- **Free Existing Resources**: Before copying new data, deallocate any memory the current object already holds.
-**Return `*this`**: End the function by returning a reference to the current object. 

## cpp03

Just inheritence and polymoephism, you can find them anywhere

[polymorphism geeksforgeeks ressource](https://www.geeksforgeeks.org/cpp/cpp-polymorphism/)

### virtual methods

virtual is a keyword used to enable polymorphism and dynamic binding.

When you declare a function as virtual in a base class, it tells the compiler to use runtime polymorphism — the actual function called is determined at runtime based on the object's actual type, not the pointer/reference type.

in simple term, the keyword `virtual` is used to tell the compler: "Wait until the program is running to decide which function to call."

Without virtual, C++ decides which function to use based on the type of the pointer (Compile-time). With virtual, it decides based on the actual object the pointer is looking at (Runtime).

1. **The Problem: Static Linkage**

Imagine you have a base class Animal and a derived class Dog.

```cpp
class Animal {
public:
    void makeSound() { cout << "Generic animal sound"; }
};

class Dog : public Animal {
public:
    void makeSound() { cout << "Woof!"; }
};
```

If you create a Dog but point to it with an Animal pointer, the computer gets confused:

```cpp
Animal* myPet = new Dog();
myPet->makeSound(); // Outputs: "Generic animal sound"
```

Even though the object is a Dog, the compiler sees an Animal* pointer and just calls the Animal version. This is called Static Linking.

2. **The Solution: The virtual Keyword**

By adding virtual to the base class, you tell C++ to look deeper into what the object actually is.
```cpp
class Animal {
public:
    virtual void makeSound() { cout << "Generic animal sound"; }
};

class Dog : public Animal {
public:
    void makeSound() override { cout << "Woof!"; } 
};

// Now...
Animal* myPet = new Dog();
myPet->makeSound(); // Outputs: "Woof!"
```

3. **Why is this useful?**

This is the heart of Polymorphism. It allows you to create a list of different objects and treat them all the same way while letting them keep their unique behaviors.
In C++, the keyword virtual is used to tell the compiler: "Wait until the program is running to decide which function to call."

Without virtual, C++ decides which function to use based on the type of the pointer (Compile-time). With virtual, it decides based on the actual object the pointer is looking at (Runtime).

1. The Problem: Static Linkage
Imagine you have a base class Animal and a derived class Dog.

```cpp
class Animal {
public:
    void makeSound() { cout << "Generic animal sound"; }
};

class Dog : public Animal {
public:
    void makeSound() { cout << "Woof!"; }
};
```

If you create a Dog but point to it with an Animal pointer, the computer gets confused:

```cpp
Animal* myPet = new Dog();
myPet->makeSound(); // Outputs: "Generic animal sound" (Wait, what?)
```

Even though the object is a Dog, the compiler sees an Animal* pointer and just calls the Animal version. This is called Static Linking.

2. The Solution: The virtual Keyword
By adding virtual to the base class, you tell C++ to look deeper into what the object actually is.

```Cpp
class Animal {
public:
    virtual void makeSound() { cout << "Generic animal sound"; }
};

class Dog : public Animal {
public:
    void makeSound() override { cout << "Woof!"; } 
};

// Now...
Animal* myPet = new Dog();
myPet->makeSound(); // Outputs: "Woof!"
```

3. Why is this useful?

This is the heart of Polymorphism. It allows you to create a list of different objects and treat them all the same way while letting them keep their unique behaviors.

**Example:**

- You have a list of `Shape*` pointers.
- The list contains `Circle`, `Square`, and `Triangle`.
- You can loop through the list and call .`draw()` on all of them.
- Because .`draw()` is virtual, the Circle draws a circle, and the Square draws a square, even though they are all just "Shapes" in your list.

#### Vtable (Virtual Table)

A vtable is a static table of function pointers created by the compiler for each class that has virtual functions.

- **What it is**: A simple array of function pointers.
- **What it stores**: The addresses of the virtual functions that an object of that class should call.
- **Quantity**: There is only one VTable per class (shared by all instances of that class).

```cpp
class Animal {
public:
    virtual void makeSound() { cout << "Generic sound"; }
    virtual void move() { cout << "Moving"; }
    void eat() { cout << "Eating"; }  // non-virtual
};

class Dog : public Animal {
public:
    void makeSound() override { cout << "Woof!"; }
    void move() override { cout << "Running"; }
};
```

**Animal's vtable:**
```
[0] -> Animal::makeSound()
[1] -> Animal::move()
```

**Dog's vtable:**

```markdown
[0] -> Dog::makeSound()
[1] -> Dog::move()
```

Each class gets one vtable shared by all objects of that class. Non-virtual functions like eat() aren't in the vtable.

#### Vptr (Virtual Pointer)

A vptr is a hidden pointer added by the compiler to each object of a class with virtual functions. It points to that class's vtable.

```cpp
Animal a;  // a has a vptr pointing to Animal's vtable
Dog d;     // d has a vptr pointing to Dog's vtable
```

**How It Works at Runtime**

```cpp
Animal* ptr = new Dog();
ptr->makeSound();
```

**Step-by-step execution:**
1. Follow `ptr` to the object (a `Dog` object)
2. Access the object's vptr (points to Dog's vtable)
3. Look up `makeSound()` in the vtable (index 0)
4. Call the function pointer found there → `Dog::makeSound()`

**step-by-step example 2**
1. The Call: You call ptr->func1();
2. The Lookup: The program looks at the object's VPTR.
3. The Jump: The VPTR leads the program to the correct VTable (either the Base or Derived one).
4. The Execution: The program looks up the address in the table and executes that specific function.

This is **called dynamic** dispatch or **late binding**.


**Why not decide at compile time**

because this is runtime phyporphism:

```cpp
Animal *a = new Dog();
```

at compile time:
- compiler only knows `a` is `Animal*`

At runtime: 
- object is actyally `Dog`

so C++ need a runtime lookup mechanism -> **vtable**

**Key Takewaays**
- **Memory Cost**: each object becomes slightly larger() 
- **Base class** → has its own vtable
- **Derived class** → has its own vtable

**Very short analogy**
- **vtable** -> manu of functions
- **vptr** -> bookmark  to the correct menu
- **virtual call** -> "check the manu first"

##### **visualization of vtable and vptr with example**

imagine this simple example:

```cpp
class Shape {
public:
    virtual void draw() { cout << "Drawing Shape"; }
    virtual void area() { cout << "Calculating Area"; }
};

class Circle : public Shape {
public:
    void draw() override { cout << "Drawing Circle"; }
    // Circle inherits area() from Shape (No override)
};

class Square : public Shape {
public:
    void draw() override { cout << "Drawing Square"; }
    void area() override { cout << "Drawing Square Area"; }
};
```
1. the vtable(stored in read-obly memory)
the compile creates one table per class, each table lists the memory adresses of the functions that class should use.

| Shape vtable | Circle vtable                  | Square vtable                     |
|--------------|--------------------------------|-----------------------------------|
| [0] → Shape::draw()  | [0] → Circle::draw()         | [0] → Square::draw()              |
| [1] → Shape::area() | [1] → Shape::area() (Inherited) | [1] → Square::area() (Overridden) |

2. the vptr and object memory layout
every time you create an object, the compiler adds a hidden vptr  to that specific instance, this pointer tells the object which "menu"(vtable) to look at.

**Case A: A Circle object**

when you call `Shape *s = new Circle();`, the memory looks like this 

```plaintext
[ Circle Object in Heap ]
+-----------------------+
| vptr -----------------|-----> [ Points to Circle vtable ]
+-----------------------+
| (other data members)  |
+-----------------------+
```

- if you call `s->draw()`, it follows `vptr` -> `Circle vtable[0]` -> runs `Circle::draw()`.
- if you call `s->area()`, it follows `vptr` -> `Circle vtable[1]` -> runs `Shape::area()`.

**Case B: A Square objet**

when you call `Shape *s = new Square();`: 

```plaintext
[ Square Object in Heap ]
+-----------------------+
| vptr -----------------|-----> [ Points to Square vtable ]
+-----------------------+
| (other data members)  |
+-----------------------+
```

- if you call `s->draw()`, it follow `vptr` -> `Square vtable[0]` -> runs `Square::draw()`.
- if you call `s->area()`, it follow `vptr` -> `Square vtable[1]` -> runs `Square::area()`.

**Summary of the "magic"**
1. **Inheritance**: If a child doesn't override a function (like `Circle::area`), its vtable simply copies the address of the parent's function.
2. **Overriding**: When a child overrides a function (like `Square::area`), the compiler replaces the parent's address with the child's address in that class's specific vtable.
3. **Dynamic Dispatch**: At runtime, the program doesn't care what the pointer type is (`Shape*`); it only cares where the **vptr** inside the object is pointing.

[geeksforgeeks vtable and vptr](https://www.geeksforgeeks.org/cpp/vtable-and-vptr-in-cpp/)


### Cpp04


### CPP05

#### Exceptions
An exception is an error that occurs during program execution.
Instead of crashing your program, C++ lets you:
- detect errors
- handle them safely
- recover from them gracefully


**1. Basic Syntax: try, catch, throw**

```cpp
#include <iostream>
using namespace std;

int main() {
    try {
        int x = 10, y = 0;
        if (y == 0)
            throw "Division by zero!"; // Throw an exception
        int result = x / y;
    }
    catch (const char* error) { // Catch the exception
        cout << "Error caught: " << error << endl;
    }
    return 0;
}
```

- **throw**: Signals that an error occurred
- **try**: Block of code that might throw an exception
- **catch**: Block that handles the exception

**2. Exception Types**

C++ allows you to throw any data type:

```cpp
try {
    throw 42;           // int
    throw "Error!";     // const char*
    throw 3.14;         // double
    throw MyException(); // custom class
}
catch (int e) { cout << "Integer: " << e; }
catch (const char* e) { cout << "String: " << e; }
catch (double e) { cout << "Double: " << e; }
catch (MyException& e) { cout << "Custom: " << e; }
```

**3. Standard Exception Classes**

C++ provides built-in exception classes in `<stdexcept>`:

```cpp
#include <stdexcept>

try {
    throw std::invalid_argument("Invalid input!");
}
catch (const std::invalid_argument& e) {
    cout << "Caught: " << e.what() << endl; // what() returns error message
}
```

**Common exceptions:**
- `std::exception` - Base class for all standard exceptions
- `std::invalid_argument` - Invalid function argument
- `std::out_of_range` - Value outside valid range
- `std::runtime_error` - Runtime problem
- `std::logic_error` - Logic error in program
- `std::bad_alloc` - Memory allocation failure
- `std::bad_cast` - Failed dynamic cast
- `std::bad_function_call` - Attempt to call an empty function object
- `std::bad_array_new_length` - Attempt to create an array with negative length
**4. Custom Exception Classes**

```cpp
class CustomException : public std::exception {
private:
    string message;
public:
    CustomException(const string& msg) : message(msg) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

try {
    throw CustomException("Something went wrong!");
}
catch (const CustomException& e) {
    cout << e.what() << endl;
}
```

**5. Multiple catch Blocks**

```cpp
try {
    // code that might throw
}
catch (const std::out_of_range& e) {
    cout << "Out of range: " << e.what() << endl;
}
catch (const std::invalid_argument& e) {
    cout << "Invalid argument: " << e.what() << endl;
}
catch (const std::exception& e) { // Catches all std::exception and derived
    cout << "General exception: " << e.what() << endl;
}
catch (...) { // Catches ANY exception type
    cout << "Unknown exception!" << endl;
}
```

**6. The noexcept Specifier**

Declares that a function doesn't throw exceptions:

```cpp
void safeFunction() noexcept {
    // If this throws, program terminates immediately
    cout << "This function is safe" << endl;
}
```

**7. Rethrowing Exceptions**

```cpp
try {
    try {
        throw std::runtime_error("Inner error");
    }
    catch (const std::exception& e) {
        cout << "Inner catch" << endl;
        throw; // Rethrow the same exception
    }
}
catch (const std::exception& e) {
    cout << "Outer catch: " << e.what() << endl;
}
```

**8. Exception Safety Guarantee**

When designing functions, aim for one of these guarantees:
- **No-throw Guarantee**: Function never throws
- **Strong Guarantee**: If exception occurs, state rolls back (all-or-nothing)
- **Basic Guarantee**: If exception occurs, class remains valid but state may change

```cpp
class Account {
private:
    double balance;
public:
    void transfer(double amount) {
        // Strong guarantee: either fully succeeds or balance unchanged
        if (amount > balance)
            throw std::invalid_argument("Insufficient funds");
        balance -= amount; // Only happens if check passes
    }
};
```

#### stack unwinding:
When an exception is thrown, C++ automatically cleans up the stack by calling destructors for all objects that were created in the try block before the exception was thrown. This process is called **stack unwinding**.

```cpp
try {
    // code that might throw
}
catch (...) {
    // exception handling
}
```
During stack unwinding, C++ ensures that all resources are properly released, preventing memory leaks and other resource management issues. This is one of the key benefits of using exceptions in C++.


### How exception flow works(very important):

when `throw` happens:
**Step 1: stack unwinding starts**
C++ destroys all local objects created in the try block in reverse order(stack behavior (LIFO)) of their creation, calling their destructors to free resources.

**Step 2: search for matching `catch` block**
it goes upward through the call stack, looking for a `catch` block that matches the type of the thrown exception.

** Step 3: execute matching `catch` block**
when a matching `catch` block is found, the program jumps to that block and executes its code to handle the exception. if no matching `catch` block is found by the time it reaches the top of the call stack, the program calls `std::terminate()` and usually crashes.

### Example of no matching catch block:

```cpp
#include <iostream>
using namespace std;
void func() {
    throw 42; // Throws an int
}
int main() {
    try {
        func();
    }
    catch (const std::string& e) { // No catch for int
        cout << "Caught string: " << e << endl;
    }
    // No catch for int, so program will terminate
    return 0;
}
```
Result: The program will call `std::terminate()` and crash because there is no `catch` block that can handle an `int` exception.


### CPP06

#### Type Casting

Type casting is the process of converting a value from one data type to another. C++ provides several casting mechanisms, each with specific use cases and safety levels.

### C-Style Casts

The traditional casting syntax inherited from C:

```cpp
double pi = 3.14159;
int approx = (int)pi;  // C-style cast: truncates to 3

// Functional cast syntax also works
int approx2 = int(pi);
```

**Pros**: Simple and concise
**Cons**: Unsafe, can perform any conversion without checks

### New-Style Casts (Introduced in C++98)

C++98 introduced four safer, more explicit casting operators:

#### static_cast

Performs safe conversions between related types. No runtime checks.

```cpp
// Numeric conversions
double d = 3.14;
int i = static_cast<int>(d);  // 3

// Inheritance (upcasting)
class Base {};
class Derived : public Base {};
Derived* d = new Derived();
Base* b = static_cast<Base*>(d);  // Safe upcast

// Pointer conversions
void* ptr = static_cast<void*>(&i);
```

#### dynamic_cast

Safe downcasting in polymorphic hierarchies. Performs runtime type checking.

```cpp
class Base { virtual void foo() {} };
class Derived : public Base {};

Base* b = new Derived();
Derived* d = dynamic_cast<Derived*>(b);  // Returns valid pointer or nullptr

// With references (throws std::bad_cast on failure)
try {
    Derived& ref = dynamic_cast<Derived&>(*b);
} catch (const std::bad_cast& e) {
    // Handle cast failure
}
```

#### const_cast

Adds or removes const/volatile qualifiers.

```cpp
const int* const_ptr = &some_int;
int* mutable_ptr = const_cast<int*>(const_ptr);  // Removes const

// Common use: calling non-const methods on const objects (dangerous!)
```

#### reinterpret_cast

Low-level casting for unrelated types. Very unsafe.

```cpp
int* int_ptr = new int(42);
char* char_ptr = reinterpret_cast<char*>(int_ptr);  // Treat int as char array

// Converting between function pointers
typedef void (*FuncPtr)();
FuncPtr func = reinterpret_cast<FuncPtr>(some_address);
```

### Best Practices

1. **Prefer static_cast** for most conversions
2. **Use dynamic_cast** for polymorphic downcasts
3. **Avoid const_cast** unless absolutely necessary
4. **Use reinterpret_cast** only for low-level operations
5. **Avoid C-style casts** in C++ code

### What Doesn't Exist in C++98

While C++98 introduced the four new-style casts above, some casting-related features were added in later standards:

- **Smart pointer casts** (`std::static_pointer_cast`, `std::dynamic_pointer_cast`, etc.) - C++11
- **std::any_cast** for casting `std::any` - C++17  
- **Casting for std::variant** (`std::get`, `std::holds_alternative`) - C++17
- **std::bit_cast** for bitwise casting - C++20

C-style casts remain available for backward compatibility but are generally discouraged in modern C++ code.

# cpp07
### Templates
Templates are a powerful feature in C++ that allow you to write generic programming code. They enable you to create functions and classes that can operate with any data type without sacrificing type safety.


# STL(Standard Template Library)
The Standard Template Library (STL) is a powerful set of C++ template classes and functions that provide common data structures and algorithms. It allows you to write efficient and reusable code without having to implement these data structures and algorithms from scratch.
### Containers
STL provides a variety of container classes that can store collections of data. Some of the most commonly used containers include:
- **std::vector**: A dynamic array that can resize itself automatically when elements are added or removed.
- **std::list**: A doubly linked list that allows for efficient insertion and deletion of elements.
- **std::deque**: A double-ended queue that allows for fast insertion and deletion at both ends.
- **std::set**: A collection of unique elements that are sorted by default.
- **std::map**: A collection of key-value pairs where each key is unique and sorted by default.
### Algorithms
STL also provides a wide range of algorithms that can be used to manipulate the data stored in the containers. Some of the most commonly used algorithms include:
- **std::sort**: Sorts a range of elements in ascending order.
- **std::find**: Searches for a specific value in a range of elements.
- **std::accumulate**: Computes the sum of a range of elements.
- **std::copy**: Copies a range of elements from one location to another.
- **std::transform**: Applies a function to a range of elements and stores the result in another range.
### Iterators
Iterators are a key component of the STL that provide a way to access and manipulate the elements stored in the containers. They are similar to pointers and can be used to traverse the elements of a container. Some of the most commonly used iterators include:
- **std::vector::iterator**: An iterator for a vector container.
- **std::list::iterator**: An iterator for a list container.
- **std::set::iterator**: An iterator for a set container.
- **std::map::iterator**: An iterator for a map container.
### Functors
Functors, also known as function objects, are objects that can be called as if they were functions. They are often used in conjunction with STL algorithms to provide custom behavior. A functor is created by defining a class that overloads the `operator()`.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
// A functor that multiplies a number by a given factor
class Multiply {
private:    int factor;
public:   Multiply(int f) : factor(f) {}
    int operator()(int x) const {
        return x * factor;
    }
};
int main() {
    vector<int> numbers = {1, 2, 3, 4, 5};
    Multiply multiplyBy2(2);
    // Use the functor with std::transform to multiply each element by 2
    transform(numbers.begin(), numbers.end(), numbers.begin(), multiplyBy2);
    // Output the modified vector
    for (int num : numbers) {
        cout << num << " "; // Output: 2 4 6 8 10
    }
    return 0;
}
```
In this example, we define a functor `Multiply` that takes an integer factor in its constructor and overloads the `operator()` to multiply a given integer by that factor. We then use this functor with the `std::transform` algorithm to multiply each element of the `numbers` vector by 2.

## some  mistakes to avoid:
1. **Not using `const` with iterators**: When using iterators, it's important to use `const` when you don't intend to modify the elements. This helps prevent accidental changes to the data and allows you to work with read-only containers.
2. **Using raw pointers instead of smart pointers**: When working with dynamic memory, it's generally safer to use smart pointers (like `std::unique_ptr` or `std::shared_ptr`) instead of raw pointers to avoid memory leaks and ensure proper resource management.
3. **Not checking for out-of-bounds access**: When using containers like `std::vector`, it's important to check for out-of-bounds access when using the `[]` operator. Instead, consider using the `at()` method, which throws an exception if you try to access an element outside the valid range.
4. **Not using the appropriate container**: Choosing the wrong container for your data can lead to inefficient code. For example, if you need fast random access, `std::vector` is a good choice, but if you need fast insertion and deletion, `std::list` might be more appropriate. Always consider the characteristics of the container and the operations you need to perform when selecting a container.
5. **Not using algorithms effectively**: The STL provides a wide range of algorithms that can simplify your code and improve performance. Make sure to familiarize yourself with these algorithms and use them when appropriate instead of writing custom loops for common operations like sorting, searching, or transforming data.

### some mistakes to avoid in code:
1. **Not including the necessary headers**: Make sure to include the appropriate header files for the STL components you are using. For example, if you're using `std::vector`, include `<vector>`, and if you're using algorithms, include `<algorithm>`.
2. **Using namespace std**: While it can be convenient to use `using namespace std;`, it can lead to name clashes and make your code less clear. It's generally better to use the `std::` prefix when referring to STL components.
3. **Not initializing containers**: Always initialize your containers before using them. For example, if you're using a `std::vector`, make sure to specify its size or use methods like `push_back()` to add elements.
4. **Modifying a container while iterating**: Be cautious when modifying a container (like adding or removing elements) while iterating through it, as this can lead to undefined behavior. If you need to modify a container while iterating, consider using a different approach, such as creating a new container to store the modified elements.
5. **Not using the correct iterator type**: When working with STL containers, make sure to use the correct iterator type. For example, if you're using a `std::vector`, use `std::vector<int>::iterator` or `auto` to ensure you're working with the correct type of iterator for that container.
6. **Reallocation invalidates**: reallocation invalidates: 
- pointers
- references
- iterators
so this is dangerous
```cpp
int *p = &vec[0]; // vec is a std::vector
vec.push_back(42); // This may cause reallocation
std::cout << *p; // Undefined behavior if reallocation occurred
```

# inside memory !!!
## `deque` vs `vector`
