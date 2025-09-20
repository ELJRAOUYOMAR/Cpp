# include <iostream>
# include <vector>

using namespace std;

/*
 * Iterators are objects that act like pointers and 
   allow you to traverse through containers 
   (like vectors, lists, maps, etc.).
   They provide a uniform way to access 
   elements regardless of the container type.
*/
int main()
{
    // this declaration not allowed in c98 use push_back
    vector<int> nums = { 10, 20, 30, 40, 50 };
    vector<int>::iterator it;

    it = nums.begin();
    // auto not allowed in c98, use the type you need(vector<int>)
    auto it2 = nums.begin() + 1;

    // dereference => don't print the Iterator, Print what its point to
    cout << "first element is: " << *it << endl;
    cout << "second element is: " << *it2 << endl;
    cout << "first element in other way : " << *nums.begin() << endl;

    // remove element from the container
    nums.erase(nums.begin(), nums.begin() + 2);
    cout << "First element after deletion is: " << *nums.begin() << endl;
}