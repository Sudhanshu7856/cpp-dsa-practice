// C++17 study examples prepared with AI assistance for review and practice.
#include <algorithm>
#include <climits>
#include <cstddef>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

using Indices = std::pair<std::size_t, std::size_t>;

// Look up the complement BEFORE inserting the current index.
// Average O(n) time, O(n) space; hash collisions can cause O(n^2).
std::optional<Indices> twoSum(const std::vector<int>& a, int target) {
    std::unordered_map<long long, std::size_t> seen;
    for (std::size_t i = 0; i < a.size(); ++i) {
        const long long need = static_cast<long long>(target) - a[i];
        const auto it = seen.find(need);
        if (it != seen.end()) return Indices{it->second, i};
        seen[a[i]] = i;
    }
    return std::nullopt;
}

// Invariant: ending is the best nonempty subarray ending here.
// O(n) time and O(1) auxiliary space. Empty input has no answer.
std::optional<long long> maxSubarray(const std::vector<int>& a) {
    if (a.empty()) return std::nullopt;
    long long ending = a[0], best = a[0];
    for (std::size_t i = 1; i < a.size(); ++i) {
        ending = std::max(static_cast<long long>(a[i]), ending + a[i]);
        best = std::max(best, ending);
    }
    return best;
}

// Remove the outgoing element and add the incoming element.
// O(n) time, O(1) auxiliary space. Reject invalid window sizes.
std::optional<long long> maxWindowSum(const std::vector<int>& a, std::size_t k) {
    if (k == 0 || k > a.size()) return std::nullopt;
    long long sum = 0;
    for (std::size_t i = 0; i < k; ++i) sum += a[i];
    long long best = sum;
    for (std::size_t i = k; i < a.size(); ++i) {
        sum -= a[i - k];
        sum += a[i];
        best = std::max(best, sum);
    }
    return best;
}

// Each iteration clears the lowest set bit. O(number of set bits).
unsigned countSetBits(unsigned n) {
    unsigned count = 0;
    while (n != 0) {
        n &= n - 1;
        ++count;
    }
    return count;
}

int main() {
    unsigned checks = 0;
    const auto check = [&checks](bool ok, const char* name) {
        if (!ok) throw std::runtime_error(name);
        ++checks;
    };
    check(twoSum({2, 7, 11, 15}, 9) == std::optional<Indices>{{0, 1}}, "two sum basic");
    check(twoSum({3, 3}, 6) == std::optional<Indices>{{0, 1}}, "duplicate values");
    check(twoSum({-3, 4, 3, 90}, 0) == std::optional<Indices>{{0, 2}}, "negative values");
    check(!twoSum({3}, 6), "cannot reuse one element");
    check(!twoSum({}, 1), "empty two sum");
    check(!twoSum({1, 2}, 8), "no pair");
    check(twoSum({INT_MIN, INT_MAX}, -1).has_value(), "safe complement arithmetic");
    check(maxSubarray({-2, 1, -3, 4, -1, 2, 1, -5, 4}) == 6, "Kadane mixed");
    check(maxSubarray({-8, -3, -6}) == -3, "all negative");
    check(maxSubarray({5}) == 5, "singleton");
    check(maxSubarray({0, 0}) == 0, "zeros");
    check(!maxSubarray({}), "empty subarray input");
    check(maxSubarray({INT_MAX, INT_MAX}) == 2LL * INT_MAX, "64-bit sum");
    check(maxWindowSum({2, 1, 5, 1, 3, 2}, 3) == 9, "sliding window");
    check(maxWindowSum({-4, -2, -7}, 2) == -6, "negative window");
    check(maxWindowSum({2, 1, 5}, 1) == 5, "window one");
    check(maxWindowSum({2, 1, 5}, 3) == 8, "whole array window");
    check(!maxWindowSum({1}, 0), "zero window");
    check(!maxWindowSum({1}, 2), "oversized window");
    check(!maxWindowSum({}, 1), "empty window input");
    check(countSetBits(0) == 0, "zero bits");
    check(countSetBits(7) == 3, "three bits");
    check(countSetBits(16) == 1, "power of two");
    check(countSetBits(17) == 2, "separated bits");
    std::cout << "All " << checks << " checks passed.\n";
}
