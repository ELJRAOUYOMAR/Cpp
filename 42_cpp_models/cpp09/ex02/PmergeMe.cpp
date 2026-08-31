#include "PmergeMe.hpp"
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <algorithm>

PmergeMe::PmergeMe() : _vecTime(0), _deqTime(0) {}

PmergeMe::PmergeMe(const PmergeMe &other)
    : _vec(other._vec), _deq(other._deq),
      _vecTime(other._vecTime), _deqTime(other._deqTime) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        _vec = other._vec;
        _deq = other._deq;
        _vecTime = other._vecTime;
        _deqTime = other._deqTime;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

void PmergeMe::parseArgs(int argc, char **argv)
{
    for (int i = 1; i < argc; ++i)
    {
        std::string arg(argv[i]);
        if (arg.empty())
            throw std::runtime_error("Error");
        for (std::size_t j = 0; j < arg.size(); ++j)
        {
            if (!std::isdigit(static_cast<unsigned char>(arg[j])))
                throw std::runtime_error("Error");
        }
        long val = std::atol(arg.c_str());
        if (val < 0 || val > 2147483647L)
            throw std::runtime_error("Error");
        _vec.push_back(static_cast<int>(val));
        _deq.push_back(static_cast<int>(val));
    }
    if (_vec.empty())
        throw std::runtime_error("Error");
}

const std::vector<int> &PmergeMe::getVector() const { return _vec; }
const std::deque<int>  &PmergeMe::getDeque()  const { return _deq; }
double PmergeMe::getVectorTime() const { return _vecTime; }
double PmergeMe::getDequeTime()  const { return _deqTime; }
std::size_t PmergeMe::getSize()  const { return _vec.size(); }

// ==============================
// Jacobsthal sequence generator
// ==============================
std::vector<std::size_t> PmergeMe::jacobsthalSequence(std::size_t n)
{
    std::vector<std::size_t> seq;
    if (n == 0)
        return seq;
    // Jacobsthal: J(0)=0, J(1)=1, J(n)=J(n-1)+2*J(n-2)
    std::size_t prev = 0;
    std::size_t curr = 1;
    while (curr < n)
    {
        seq.push_back(curr);
        std::size_t next = curr + 2 * prev;
        prev = curr;
        curr = next;
    }
    return seq;
}

// ==============================
//  Binary insertion helpers
// ==============================
void PmergeMe::binaryInsertVec(std::vector<int> &sorted, int value)
{
    std::vector<int>::iterator pos = std::lower_bound(sorted.begin(), sorted.end(), value);
    sorted.insert(pos, value);
}

void PmergeMe::binaryInsertDeq(std::deque<int> &sorted, int value)
{
    std::deque<int>::iterator pos = std::lower_bound(sorted.begin(), sorted.end(), value);
    sorted.insert(pos, value);
}

// ==============================
//  Ford-Johnson for std::vector
// ==============================
void PmergeMe::fjSortVec(std::vector<int> &arr)
{
    if (arr.size() <= 1)
        return;

    // Step 1: Form pairs and find the larger of each pair
    std::vector<std::pair<int, int> > pairs;
    bool hasStraggler = false;
    int straggler = 0;

    for (std::size_t i = 0; i + 1 < arr.size(); i += 2)
    {
        if (arr[i] > arr[i + 1])
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        else
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
    }
    if (arr.size() % 2 != 0)
    {
        hasStraggler = true;
        straggler = arr[arr.size() - 1];
    }

    // Step 2: Recursively sort the larger elements (winners)
    std::vector<int> winners;
    for (std::size_t i = 0; i < pairs.size(); ++i)
        winners.push_back(pairs[i].first);

    fjSortVec(winners);

    // Step 3: Rebuild pairs to track which loser goes with which winner
    // After sorting winners, find the associated losers
    std::vector<int> pend;
    for (std::size_t i = 0; i < winners.size(); ++i)
    {
        for (std::size_t j = 0; j < pairs.size(); ++j)
        {
            if (pairs[j].first == winners[i])
            {
                pend.push_back(pairs[j].second);
                pairs[j].first = -1; // mark as used
                break;
            }
        }
    }

    // Step 4: Build the main chain from winners, insert b1 at the front
    std::vector<int> mainChain;
    if (!pend.empty())
    {
        mainChain.push_back(pend[0]); // b1 is always <= a1
    }
    for (std::size_t i = 0; i < winners.size(); ++i)
        mainChain.push_back(winners[i]);

    // Step 5: Insert remaining pend elements using Jacobsthal order
    if (pend.size() > 1)
    {
        std::vector<std::size_t> jacob = jacobsthalSequence(pend.size());
        std::vector<bool> inserted(pend.size(), false);
        inserted[0] = true;

        for (std::size_t ji = 0; ji < jacob.size(); ++ji)
        {
            std::size_t idx = jacob[ji];
            // Insert from jacob[ji] down to previous jacobsthal index
            std::size_t prevIdx = (ji > 0) ? jacob[ji - 1] : 0;
            for (std::size_t k = idx; k > prevIdx; --k)
            {
                if (k < pend.size() && !inserted[k])
                {
                    binaryInsertVec(mainChain, pend[k]);
                    inserted[k] = true;
                }
            }
        }
        // Insert any remaining elements not covered by Jacobsthal
        for (std::size_t i = 1; i < pend.size(); ++i)
        {
            if (!inserted[i])
                binaryInsertVec(mainChain, pend[i]);
        }
    }

    // Step 6: Insert straggler if present
    if (hasStraggler)
        binaryInsertVec(mainChain, straggler);

    arr = mainChain;
}

// ==============================
//  Ford-Johnson for std::deque
// ==============================
void PmergeMe::fjSortDeq(std::deque<int> &arr)
{
    if (arr.size() <= 1)
        return;

    // Step 1: Form pairs
    std::deque<std::pair<int, int> > pairs;
    bool hasStraggler = false;
    int straggler = 0;

    for (std::size_t i = 0; i + 1 < arr.size(); i += 2)
    {
        if (arr[i] > arr[i + 1])
            pairs.push_back(std::make_pair(arr[i], arr[i + 1]));
        else
            pairs.push_back(std::make_pair(arr[i + 1], arr[i]));
    }
    if (arr.size() % 2 != 0)
    {
        hasStraggler = true;
        straggler = arr[arr.size() - 1];
    }

    // Step 2: Recursively sort the larger elements
    std::deque<int> winners;
    for (std::size_t i = 0; i < pairs.size(); ++i)
        winners.push_back(pairs[i].first);

    fjSortDeq(winners);

    // Step 3: Find associated losers for each sorted winner
    std::deque<int> pend;
    for (std::size_t i = 0; i < winners.size(); ++i)
    {
        for (std::size_t j = 0; j < pairs.size(); ++j)
        {
            if (pairs[j].first == winners[i])
            {
                pend.push_back(pairs[j].second);
                pairs[j].first = -1; // mark as used
                break;
            }
        }
    }

    // Step 4: Build main chain
    std::deque<int> mainChain;
    if (!pend.empty())
        mainChain.push_back(pend[0]);
    for (std::size_t i = 0; i < winners.size(); ++i)
        mainChain.push_back(winners[i]);

    // Step 5: Insert pend using Jacobsthal order
    if (pend.size() > 1)
    {
        std::vector<std::size_t> jacob = jacobsthalSequence(pend.size());
        std::vector<bool> inserted(pend.size(), false);
        inserted[0] = true;

        for (std::size_t ji = 0; ji < jacob.size(); ++ji)
        {
            std::size_t idx = jacob[ji];
            std::size_t prevIdx = (ji > 0) ? jacob[ji - 1] : 0;
            for (std::size_t k = idx; k > prevIdx; --k)
            {
                if (k < pend.size() && !inserted[k])
                {
                    binaryInsertDeq(mainChain, pend[k]);
                    inserted[k] = true;
                }
            }
        }
        for (std::size_t i = 1; i < pend.size(); ++i)
        {
            if (!inserted[i])
                binaryInsertDeq(mainChain, pend[i]);
        }
    }

    // Step 6: Insert straggler
    if (hasStraggler)
        binaryInsertDeq(mainChain, straggler);

    arr = mainChain;
}

// ==============================
//  Public sort wrappers with timing
// ==============================
void PmergeMe::sortVector()
{
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    fjSortVec(_vec);
    clock_gettime(CLOCK_MONOTONIC, &end);
    _vecTime = (end.tv_sec - start.tv_sec) * 1e6
             + (end.tv_nsec - start.tv_nsec) / 1e3;
}

void PmergeMe::sortDeque()
{
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    fjSortDeq(_deq);
    clock_gettime(CLOCK_MONOTONIC, &end);
    _deqTime = (end.tv_sec - start.tv_sec) * 1e6
             + (end.tv_nsec - start.tv_nsec) / 1e3;
}
