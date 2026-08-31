# CPP Module 09 — STL

This module focuses on the **C++ Standard Template Library (STL)**: containers, iterators, and algorithms.  
Each exercise uses a **different container**, and once a container is used in an exercise, it's **forbidden** in the following ones.

| Exercise | Container(s) Used | Program |
|----------|-------------------|---------|
| ex00 | `std::map` | `btc` — Bitcoin Exchange |
| ex01 | `std::stack` | `RPN` — Reverse Polish Notation |
| ex02 | `std::vector` + `std::deque` | `PmergeMe` — Ford-Johnson Sort |

---

## Ex00 — Bitcoin Exchange (`btc`)

### What it does
Takes an input file of `date | value` lines and multiplies each value by the BTC exchange rate on that date (from `data.csv`). If the exact date doesn't exist in the database, it uses the **closest lower date**.

### Why `std::map`?
- `std::map` stores key-value pairs in **sorted order** (by date string, which works because dates are `YYYY-MM-DD`).
- The `lower_bound()` method gives O(log n) lookup to find the exact date or the nearest one below it — exactly what the subject requires.
- No other container offers this sorted key-value lookup as naturally.

### Usage
```bash
cd ex00 && make
./btc input.txt
```

### Error handling
- Missing file → `Error: could not open file.`
- Bad date format → `Error: bad input => <line>`
- Negative value → `Error: not a positive number.`
- Value > 1000 → `Error: too large a number.`

---

## Ex01 — Reverse Polish Notation (`RPN`)

### What it does
Evaluates a mathematical expression in **Reverse Polish Notation** (postfix notation).  
Operands are single digits (0–9). Supported operators: `+ - * /`.

### Why `std::stack`?
- RPN evaluation is the **textbook use case** for a stack:
  1. Read a token left to right
  2. If it's a number → push onto the stack
  3. If it's an operator → pop two operands, apply the operator, push the result
  4. At the end, the single remaining element is the answer
- LIFO (Last In, First Out) is exactly the access pattern needed.

### Usage
```bash
cd ex01 && make
./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"   # → 42
./RPN "7 7 * 7 -"                     # → 42
./RPN "1 2 * 2 / 2 * 2 4 - +"        # → 0
./RPN "(1 + 1)"                       # → Error
```

---

## Ex02 — PmergeMe (Ford-Johnson Merge-Insertion Sort)

This is the most complex exercise. The program sorts a sequence of positive integers using the **Ford-Johnson algorithm** (also called **merge-insertion sort**), implemented separately for `std::vector` and `std::deque`, then compares their performance.

### Why `std::vector` and `std::deque`?
- **`std::vector`**: contiguous memory → excellent cache locality, fast random access for binary search. Insertions in the middle are O(n) due to shifting, but the cache advantage often compensates.
- **`std::deque`**: double-ended queue with chunked memory. Insertions at both ends are O(1), and middle insertions can be slightly more efficient than vector since less data needs to be moved (chunks vs. contiguous block). However, the non-contiguous memory hurts cache performance.
- Comparing these two reveals the **trade-off** between cache locality (vector) and insertion efficiency (deque).

### Usage
```bash
cd ex02 && make
./PmergeMe 3 5 9 7 4
./PmergeMe $(shuf -i 1-100000 -n 3000 | tr "\n" " ")
```

### Output format
```
Before: 3 5 9 7 4
After:  3 4 5 7 9
Time to process a range of 5 elements with std::vector : 0.00031 us
Time to process a range of 5 elements with std::deque  : 0.00014 us
```

---

### The Ford-Johnson Algorithm — Step by Step

The Ford-Johnson merge-insertion sort minimizes the number of **comparisons** needed to sort a sequence. It was described by Ford and Johnson in 1959 and detailed in Knuth's *The Art of Computer Programming, Vol. 3, p. 184*.

#### Step 1 — Pairing

Split the input into **pairs** of two adjacent elements.  
For each pair, compare and identify the **winner** (larger) and the **loser** (smaller).  
If the total count is odd, the leftover element is the **straggler**.

```
Input:   [3, 5, 9, 7, 4]
Pairs:   (5,3)  (9,7)      ← winner first, loser second
Straggler: 4
```

#### Step 2 — Recursive sort of winners

Take all the winners and **recursively** apply the same Ford-Johnson algorithm to sort them.  
This is the "merge" part — we recursively break down the problem.

```
Winners: [5, 9]  →  sorted: [5, 9]
```

#### Step 3 — Build the main chain

The sorted winners form the **main chain**.  
The first loser (`b₁`) is always ≤ the first winner (`a₁`), so insert `b₁` at the front — this costs **zero comparisons**.

```
Main chain: [3, 5, 9]
              ↑b₁  ↑a₁  ↑a₂
Remaining pend (losers to insert): [7]
```

#### Step 4 — Jacobsthal insertion order

This is the **key insight** of Ford-Johnson. Instead of inserting the remaining losers left-to-right (which would be suboptimal), we insert them in an order derived from the **Jacobsthal sequence**:

```
Jacobsthal numbers:  0, 1, 1, 3, 5, 11, 21, 43, 85, ...
Formula:  J(n) = J(n-1) + 2 * J(n-2)
```

The insertion groups are:

| Group | Insert indices (descending within group) |
|-------|------------------------------------------|
| 1st | b₃ |
| 2nd | b₅, b₄ |
| 3rd | b₁₁, b₁₀, b₉, b₈, b₇, b₆ |
| ... | ... |

**Why this order?**  
Each loser `bₖ` is ≤ its paired winner `aₖ`. When we insert `bₖ`, we only need to binary-search up to `aₖ`'s position in the main chain (not the entire chain). By inserting in Jacobsthal order (from larger indices to smaller), we maximize the cases where the search range is a **power of 2** — which is where binary search is most efficient (no wasted comparisons).

#### Step 5 — Binary search insertion

Each pending element is inserted into the main chain using **binary search** (`std::lower_bound`), which finds the correct position in O(log n) comparisons.

```
Insert 7 into [3, 5, 9]:
  Binary search → position 2
  Result: [3, 5, 7, 9]
```

#### Step 6 — Insert the straggler

If there was an odd element out, insert it last using binary search.

```
Insert 4 into [3, 5, 7, 9]:
  Binary search → position 1
  Final: [3, 4, 5, 7, 9] ✓
```

### Complexity

| Metric | Value |
|--------|-------|
| Comparisons | Near-optimal: ≈ `⌈log₂(n!)⌉` — provably close to the information-theoretic minimum |
| Time complexity | O(n log² n) — due to recursive pairing + binary insertions |
| Space complexity | O(n) — for the auxiliary chains |

### Why Ford-Johnson matters

For small to medium `n`, Ford-Johnson uses **fewer comparisons** than quicksort, mergesort, or heapsort. It's not the fastest in wall-clock time (the overhead of bookkeeping is high), but it achieves the theoretical minimum number of comparisons for many input sizes. This makes it important in the study of **comparison-based sorting lower bounds**.

---

## Compilation

All exercises compile with:
```bash
c++ -Wall -Wextra -Werror -std=c++98
```

No C++11 features, no C functions (`malloc`, `printf`, `free`), no `using namespace`, no `friend`.
