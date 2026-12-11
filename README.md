# C++ DSA Practice

A focused study repository for interview preparation: **four algorithms, clear invariants, complexity analysis, and 24 executable checks**.

[![C++ checks](https://github.com/Sudhanshu7856/cpp-dsa-practice/actions/workflows/cpp.yml/badge.svg)](https://github.com/Sudhanshu7856/cpp-dsa-practice/actions/workflows/cpp.yml)

> Starter implementations and checks were prepared with AI assistance. This is a learning workspace, not a record of independently completed LeetCode submissions. The practice goal is to explain, modify, and reimplement each solution without assistance.

## Contents

| Function | Pattern | Time | Auxiliary space |
| --- | --- | --- | --- |
| twoSum | Hash map of previously seen values | Average O(n), worst O(n²) | O(n) |
| maxSubarray | Kadane’s algorithm | O(n) | O(1) |
| maxWindowSum | Fixed-size sliding window | O(n) | O(1) |
| countSetBits | Clear the lowest set bit | O(b), where b is the number of set bits | O(1) |

[Read the C++ source](practice.cpp) · [View automated checks](../../actions)

## Build and run

Requires a C++17 compiler, such as GCC. No third-party libraries are needed.

~~~sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic practice.cpp -o practice
./practice
~~~

On Windows PowerShell, use \.\practice.exe after compiling. Successful execution reports **All 24 checks passed.** A failed check exits unsuccessfully. GitHub Actions compiles and runs the checks on pushes and pull requests.

## Understand the solutions

### 1. Two Sum

For each element x, search for target − x in a map containing only earlier elements. Look up before inserting so that one element cannot be used twice. For [3, 3] and target 6, the second 3 finds the first at index 0, producing indices (0, 1). An optional result represents the absence of a valid pair. Complement arithmetic uses long long to avoid 32-bit subtraction overflow.

**Explain in an interview:** Why does the brute-force approach take O(n²)? Why must lookup happen before insertion? Why is hash-map lookup only constant time on average?

### 2. Maximum Subarray

At each index, either extend the previous subarray or start a new one. Track the best sum ending at the current position separately from the best sum overall. Initialise both from the first element so all-negative arrays return the largest element, not zero. Example: [-8, -3, -6] gives −3. Empty input returns no result.

**Explain in an interview:** What does each variable represent? Why can a negative running prefix be discarded? How would you also return start and end indices?

### 3. Maximum fixed-window sum

Sum the first k elements, then slide by subtracting the element that leaves and adding the element that enters. For [2, 1, 5, 1, 3, 2] and k = 3, window sums are 8, 7, 9, 6; the answer is 9. Reject k = 0 or k larger than the array.

**Explain in an interview:** Why does each slide take O(1)? How does a fixed window differ from Kadane’s variable-length subarray?

### 4. Count set bits

For unsigned n, n & (n − 1) removes its lowest set bit. Repeat until n becomes zero. For 7 (binary 111), the sequence is 111 → 110 → 100 → 0, so there are three set bits.

**Explain in an interview:** Why does the expression clear one bit? What happens for zero and powers of two?

## Checks and boundaries

The 24 checks cover ordinary examples, duplicates, negative values, missing pairs, empty arrays, single-element inputs, all-negative subarrays, zero/oversized windows, full-array windows, and bit-count boundaries. Sum functions use long long and assume the total fits within that type. countSetBits accepts unsigned values.

## Practice checklist

- [ ] Trace every algorithm on paper and explain its invariant.
- [ ] Reimplement each function without viewing the starter code.
- [ ] Add your own edge cases and explain why they matter.
- [ ] Extend Kadane’s algorithm to return the chosen indices.
- [ ] Add Two Pointers, Binary Search, and recursion exercises.

Mark tasks complete only after doing the practice. Add short notes on mistakes and trade-offs as you learn.
