# Q8. Maximum Coins From K Consecutive Bags

## 1. Problem statement

Bags sit at integer positions along a line. Each entry `[l, r, c]` means every bag from l through r contains c coins. The intervals do not overlap. All other bags are empty.

Choose exactly k consecutive positions to collect the most coins.

**Example** — `coins = [[1,3,2], [5,6,5], [9,11,3]]` and `k = 5`.

![The five bags at positions 2 through 6 contain 2, 2, 0, 5 and 5 coins.](diagrams/bags.svg)

The best sum is **14**. Notice that the winning window starts inside the first interval.

## 2. How should we start thinking?

For a small array, sliding a fixed-size window is straightforward. Here the coordinates can reach a billion. There might be just three intervals separated by millions of empty bags.

We need to solve two problems. Which windows deserve a look? And how do we sum a window without visiting all the intervals it touches?

## 3. Building the intuition

Imagine moving a window one step to the right. All its middle bags stay put. Only the outgoing and incoming bags matter.

![Shifting the first window right loses two coins and gains five. The total rises to fourteen.](diagrams/shift.svg)

As long as the amounts entering and leaving stay constant, each step changes our sum by the same amount. The best window can be moved towards a boundary.

## 4. Why do two types of window suffice?

Take the **leftmost** optimal window `[s, e]` for a positive total. Moving it left must lose coins, otherwise an equally good earlier window exists. So the last bag at e holds more than the bag at `s - 1`.

Suppose s is not an interval start and e is not an interval end.

- At s, the amount is at most the amount at `s - 1`. It either stayed the same or dropped to zero.
- At `e + 1`, the amount is at least the amount at e. It either stayed the same or increased.

Moving right would gain more than it loses. That contradicts optimality. Therefore some optimal window **starts at an interval start or ends at an interval end**.

For each interval `[l, r]` check `[l, l+k-1]` and `[r-k+1, r]`. That's at most 2n windows.

## 5. Why is scanning all overlaps still too slow?

A single window can touch nearly every interval. Scanning them for every candidate can still take O(n²). Binary searching for one overlap also leaves a problem. Both its left and right neighbours may contribute.

Instead, define `F(x)` to be all coins through position x, including x.

![The complete interval totals are 6, 10 and 9. The running totals are 6, 16 and 25.](diagrams/prefix.svg)

## 6. How do we calculate F(x) in O(log n)?

Sort intervals by start. Use `upper_bound` to find the last interval i whose start is at most x. All earlier intervals are complete. Later intervals have not started.

- If no interval has started, return 0.
- Take `prefix[i]` for the i complete intervals preceding it.
- Add `(min(x, end[i]) - start[i] + 1) × value[i]`.

For `F(5)` we get 6 + 5 = 11. For `F(8)` the second interval has ended, so the contribution stops at 6 and the total stays 16.

## 7. How does this match the usual prefix formula?

Your familiar formula is `P[r+1] - P[l]`, where P counts everything **before** its argument. Here F includes the position itself, so the equivalent formula is `F(r) - F(l-1)`.

![F of 6 includes sixteen coins. Removing F of 1 leaves fourteen.](diagrams/subtract.svg)

## 8. Complete dry run

| Interval | Start-aligned window | Sum | End-aligned window | Sum |
|---|---|---:|---|---:|
| [1, 3] | [1, 5] | 11 | [−1, 3] | 6 |
| [5, 6] | [5, 9] | 13 | **[2, 6]** | **14** |
| [9, 11] | [9, 13] | 9 | [7, 11] | 9 |

Checking only interval starts would have returned 13.

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        sort(coins.begin(), coins.end());
        int n = static_cast<int>(coins.size());
        vector<long long> starts(n), prefix(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            const auto& v = coins[i];
            starts[i] = v[0];
            prefix[i + 1] = prefix[i] + (v[1] - starts[i] + 1) * v[2];
        }

        // Coins in all bags up to and including x.
        auto F = [&](long long x) -> long long {
            int i = static_cast<int>(
                upper_bound(starts.begin(), starts.end(), x) - starts.begin()
            ) - 1;
            if (i < 0) return 0;
            long long last = min(x, 1LL * coins[i][1]);
            return prefix[i] + (last - starts[i] + 1) * coins[i][2];
        };

        long long best = 0;
        for (const auto& v : coins) {
            long long l = v[0], r = v[1];
            best = max(best, F(l + k - 1) - F(l - 1));
            best = max(best, F(r) - F(r - k));
        }
        return best;
    }
};
```

## 10. Complexity analysis

Sorting costs O(n log n). Building the prefixes costs O(n). Each of at most 2n windows needs two binary searches. Overall this is **O(n log n) time and O(n) extra space**, independent of the coordinate range.

## 11. Mistakes to remember from the range-count attempt

- For overlapping intervals, the intersection ends at `min(e, intervalEnd)`. Using `max` includes bags outside the overlap.
- Use inclusive lengths. The range `[5, 5]` contains one bag.
- Accumulate products in 64 bits. Sorting here modifies the order of the input intervals.

## 12. Key takeaways

> Use boundaries to reduce the number of windows. Use a prefix over intervals to reduce the work per window.

**Practice** — [LeetCode 3413 · Maximum Coins From K Consecutive Bags](https://leetcode.com/problems/maximum-coins-from-k-consecutive-bags/)
