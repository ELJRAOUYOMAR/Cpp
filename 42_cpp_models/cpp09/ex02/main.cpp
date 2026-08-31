#include "PmergeMe.hpp"
#include <iostream>
#include <iomanip>

static void printSequence(const std::vector<int> &seq)
{
    for (std::size_t i = 0; i < seq.size(); ++i)
    {
        if (i > 0)
            std::cout << " ";
        std::cout << seq[i];
    }
    std::cout << std::endl;
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    PmergeMe pm;

    try
    {
        pm.parseArgs(argc, argv);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    std::cout << "Before: ";
    printSequence(pm.getVector());

    pm.sortVector();
    pm.sortDeque();

    std::cout << "After:  ";
    {
        const std::vector<int> &sorted = pm.getVector();
        for (std::size_t i = 0; i < sorted.size(); ++i)
        {
            if (i > 0)
                std::cout << " ";
            std::cout << sorted[i];
        }
        std::cout << std::endl;
    }

    std::cout << std::fixed << std::setprecision(5);
    std::cout << "Time to process a range of " << pm.getSize()
              << " elements with std::vector : " << pm.getVectorTime() << " us" << std::endl;
    std::cout << "Time to process a range of " << pm.getSize()
              << " elements with std::deque  : " << pm.getDequeTime() << " us" << std::endl;

    return 0;
}
