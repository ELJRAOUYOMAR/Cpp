#include <iostream>

class NewOverloading {
public: 
    static void* operator new(std::size_t size) {
        std::cout << "A allocation allocates" << size << std::endl;
        // return NULL; // nothing is allocated here, so we overload of the code of the new operator, but just with the objects of this class
        return std::malloc(size);
    }

    static void operator delete(void* p) {
        std::free(p);
        std::cout << "free the allocation" << std::endl;
    }
    
    // works with array of allocation
    static void* operator new[](std::size_t size) {
        std::cout << "allocating array of NewOverloading, bytes = " << size << std::endl;
        return std::malloc(size);
    }

    static void operator delete[](void* p) {
        std::cout << "Deallocating array of NewOverloading" << std::endl;
        std::free(p);
    }
};

int main()
{

    NewOverloading* new_alloc = new NewOverloading(); // uses A::operator new
    delete new_alloc;

    std::cout << "Array allocation" << std::endl;
    // allocates an array of pointers
    NewOverloading* array_alloc =  new NewOverloading[10];
    delete[] array_alloc;

    return 0;
}