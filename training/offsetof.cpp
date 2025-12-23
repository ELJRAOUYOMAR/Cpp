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