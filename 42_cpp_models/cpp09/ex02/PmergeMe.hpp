#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <string>

class PmergeMe
{
    public:
        PmergeMe();
        PmergeMe(const PmergeMe &other);
        PmergeMe &operator=(const PmergeMe &other);
        ~PmergeMe();

        void parseArgs(int argc, char **argv);

        void sortVector();
        void sortDeque();

        const std::vector<int> &getVector() const;
        const std::deque<int> &getDeque() const;

        double getVectorTime() const;
        double getDequeTime() const;

        std::size_t getSize() const;

    private:
        std::vector<int> _vec;
        std::deque<int>  _deq;
        double           _vecTime;
        double           _deqTime;

        // Ford-Johnson merge-insert sort for std::vector
        void fjSortVec(std::vector<int> &arr);
        void binaryInsertVec(std::vector<int> &sorted, int value);

        // Ford-Johnson merge-insert sort for std::deque
        void fjSortDeq(std::deque<int> &arr);
        void binaryInsertDeq(std::deque<int> &sorted, int value);

        // Jacobsthal number generator
        static std::vector<std::size_t> jacobsthalSequence(std::size_t n);
};

#endif
