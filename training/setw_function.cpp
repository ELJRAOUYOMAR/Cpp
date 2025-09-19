# include <iostream>
# include <iomanip> // requires for setw

using namespace std;

int main()
{
    cout << setw(10) << "Hi" << endl;   // right-aligned in a field of width 10
    cout << setw(10) << 123 << endl;   // right-aligned number    
    cout << setw(10) << "HelloWorld!" << endl;  // longer than 10, so printed fully 

    cout << "###################################\n";

    cout << left;  // make text left-aligned (default is right-aligned for numbers)

    cout << setw(15) << "Name"
         << setw(10) << "Age"
         << setw(15) << "City" << endl;
        
    cout << setw(15) << "Mohamed"
         << setw(10) << 23
         << setw(15) << "Rabat" << endl;
    
    cout << setw(15) << "Ali"
         << setw(10) << 22
         << setw(15) << "CasaBlanca" << endl;
    
    cout << setw(15) << "Othman"
    << setw(10) << 23
    << setw(15) << "Tanger" << endl;

    cout << "#####################################\n";
    // change the padding character to -
    cout << setfill('-') << setw(10) << 42 << endl;

    return 0;
}