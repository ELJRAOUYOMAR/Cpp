#include <iostream>
#include <iterator>

// input iterator reads data sequentially
/*
You can:
move forward only (++it)
read the current value (*it)
compare iterators (!=, ==)

You cannot:
move backward
modify elements through it
access random positions directly

A classic example is std::istream_iterator.
*/
/*
 * Create an input iterator that reads int values from std::cin.
 * This iterator adapts the input stream to iterator-based algorithms.
 * std::istream_iterator is not a container; it is an iterator adaptor
 * that fetches values from the stream lazily.
 */
int main()
{
    std::cout << "type something (10, 20, 30)..." << std::endl;

    std::istream_iterator<int> input(std::cin);
    std::istream_iterator<int> end;

    while (input != end) {
        // READ → MOVE → READ → MOVE not jump anywhere anytime
        std::cout << *input << std::endl;
        ++input;
    }

    return 0;
}