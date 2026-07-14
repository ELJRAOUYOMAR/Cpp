#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <stdexcept>  // for out_of_range


template <typename T>

class Array {
private:
    T *a;
    unsigned int array_size;
public:
    Array() : a(NULL), array_size(0) {}
    
    Array(unsigned int n) : a(new T[n]()), array_size(n) {}
    
    Array(const Array &other) : a(new T[other.array_size]), array_size(other.array_size) {
        for (unsigned int i = 0; i < array_size; i++)
            a[i] = other.a[i];
    }

    ~Array() { delete[] a; }
    
    Array &operator=(const Array &other) {
        if (this != &other) {
            // If allocation fails, old data is not lost.
            T* newData = new T[other.array_size];
            for (unsigned int i = 0; i < other.array_size; i ++)
                newData[i] = other.a[i];
            delete[] a;
            a = newData;
            array_size = other.array_size;
        }
        return *this;
    }

    T &operator[] (unsigned int idx) {
        if (idx >= array_size)
            throw std::out_of_range("Index is out of range");
        return a[idx];
    }

    const T &operator[] (unsigned int idx) const {
        if (idx >= array_size)
            throw std::out_of_range("Index is out of range");
        return a[idx];
    }

    unsigned int size() const { return array_size; }
};

#endif

