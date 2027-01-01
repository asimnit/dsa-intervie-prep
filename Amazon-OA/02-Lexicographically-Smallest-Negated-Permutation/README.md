# Q2. Lexicographically Smallest Negated Permutation

## 1. Problem statement

Given `n` and `target`, construct the lexicographically smallest array whose sum is `target` and whose absolute values form a permutation of size `n`. Return an empty array if it's impossible.

**Example** — `n = 5, target = 1` gives `[-5, -2, 1, 3, 4]`. Its sum is −5 − 2 + 1 + 3 + 4 = 1.

### Why are we choosing only 1 to n?

That's what “permutation of size n” means here. Each number from 1 through n must occur exactly once after removing signs. For example, using both 2 and −2 repeats magnitude 2.

![Removing signs and sorting gives exactly 1, 2, 3, 4, 5.](diagrams/absolute.svg)

## 2. How should we start thinking?

We could try both signs for every number. That's already `2ⁿ` choices. For each successful choice, sorting the values puts the smallest element first and gives its best ordering.

Can we decide the signs directly?

## 3. Building the intuition

Start with all positive values. Their sum is `S = n(n + 1) / 2`. For n = 5, we have 15. The target is 1, so we need to **reduce** the sum by 14.

Changing +5 to −5 first removes 5 and then subtracts another 5. The sum drops by 10.

![Negating 5 reduces 15 to 5. Negating 2 reduces 5 to 1.](diagrams/flip.svg)

In general, switching `+x` to `−x` reduces the sum by `2x`.

## 4. Why check `diff % 2 != 0`?

Every sign change removes an even amount. No combination of even reductions can remove an odd amount.

![Starting from 15, the targets 9, 11, 13 and 15 require even reductions. The targets between them are impossible.](diagrams/reachable.svg)

For instance, 14 lies between −15 and 15, but we would need to remove exactly 1. This explains both early checks.

- A target outside `[-S, S]` is too large in magnitude.
- An odd `S - target` is impossible even when the target is inside the range.

## 5. Which number should we negate first?

Compare `[-5, -2, 1, 3, 4]` and `[-4, -3, 1, 2, 5]`. Both sum to 1. The first wins immediately because −5 is smaller than −4.

Consider magnitudes from n down to 1. Negate the current number whenever its cost fits the remaining reduction.

## 6. Could taking a large number leave us stuck?

Divide the remaining reduction by two. We now need a subset of `1…x` with sum `need`.

These consecutive integers can form every sum from 0 to `x(x + 1) / 2`. Here's why. With 1 alone we can form 0 and 1. If the smaller numbers cover 0 through T, adding x also covers x through T + x. Since `x ≤ T + 1`, the ranges touch or overlap.

If `need ≥ x`, taking x leaves at most the sum of all smaller numbers. If `need < x`, taking x overshoots. This proves the greedy choice stays feasible.

## 7. Can we avoid sorting at the end?

Yes. The negatives appear in increasing order, starting with the most negative. Write them from the left. Positive numbers arrive largest first, so write them from the right.

![The left pointer writes −5 then −2. The right pointer writes 4, 3 and 1.](diagrams/pointers.svg)

## 8. Dry run

| x | Reduction before | Cost | Choice | Reduction left |
|---:|---:|---:|---:|---:|
| 5 | 14 | 10 | −5 | 4 |
| 4 | 4 | 8 | +4 | 4 |
| 3 | 4 | 6 | +3 | 4 |
| 2 | 4 | 4 | −2 | 0 |
| 1 | 0 | 2 | +1 | 0 |

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> lexSmallestNegatedPerm(int n, long long target) {
        long long sum = 1LL * n * (n + 1) / 2;
        if (target < -sum || target > sum) return {};
        long long diff = sum - target;
        if (diff % 2 != 0) return {};

        vector<int> ans(n);
        int left = 0, right = n - 1;
        for (int x = n; x >= 1; --x) {
            if (2LL * x <= diff) {
                ans[left++] = -x;
                diff -= 2LL * x;
            } else {
                ans[right--] = x;
            }
        }
        return ans;
    }
};
```

## 10. Complexity analysis

One descending pass takes **O(n) time**. The output uses O(n) space. Both pointers and the remaining reduction use **O(1) extra space**.

## 11. Mistakes to remember from the first implementations

- `target - sum` makes the remaining reduction negative for a smaller target. Use `sum - target`.
- A 64-bit sum still needs a 64-bit difference. For n = 100,000, even S exceeds a signed 32-bit integer.
- At target −S, every sign is negative. At S, every sign is positive.

## 12. Key takeaways

> Turning +x into −x costs 2x. Check range and parity, take the largest feasible magnitude, then build the sorted answer from both ends.

**Practice** — [LeetCode 3752](https://leetcode.com/problems/lexicographically-smallest-negated-permutation-that-sums-to-target/)
