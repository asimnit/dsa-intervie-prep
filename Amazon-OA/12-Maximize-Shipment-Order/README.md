# Q12. Maximize Shipment Order

## 1. Problem statement

You have a permutation of 1 through n. Choose **exactly one** contiguous window of length k and sort it in ascending order. Return the lexicographically largest possible resulting array. Assume `1 ≤ k ≤ n`. All values are distinct.

**Example** — `a = [8, 6, 2, 4, 7, 5, 1, 3]` and `k = 4`.

Sort `[2, 4, 7, 5]` to get **`[8, 6, 2, 4, 5, 7, 1, 3]`**.

Why would we start at index 2 when sorting farther right seems safer?

## 2. How should we start thinking?

Try every window, sort a copy and compare the complete results. With n possible starts and a potentially large k, this repeats almost the same work.

Instead, ask what sorting can do at the **first position that changes**. The sorted order puts the smallest remaining value there. If that position changes, it must get smaller.

## 3. Building the intuition

An unchanged answer beats every changed answer. So our first check is whether any k consecutive elements are already increasing.

![Sorting the increasing window 1, 2, 4 keeps the whole permutation unchanged.](diagrams/no-change.svg)

The operation is still mandatory. Returning the original array means we can perform it on that already sorted window. In our main example there is no increasing run of length 4.

## 4. Why start with the rightmost window?

Let `s = n - k`. Sorting from s leaves every position before s untouched. This gives us a result that any better candidate must beat.

![Sorting from index 4 changes 7 to 1. All earlier positions remain unchanged.](diagrams/baseline.svg)

Any earlier window that changes an index before s immediately loses. At the first changed position it places a smaller value, while the rightmost window kept the original.

## 5. What does “extend left only if earlier elements stay unchanged” mean?

Move the start from 4 to 3. The window is `[4, 7, 5, 1]`. After sorting, 1 takes the place of 4 at index 3. We lose before reaching index 4.

Now move the start one more step left. The window becomes `[2, 4, 7, 5]`. The troublesome 1 just fell out of the window.

![Starting at 3 changes position 3. Starting at 2 leaves both positions 2 and 3 unchanged.](diagrams/extend.svg)

The sorted result is `[2, 4, 5, 7]` inside the window. The earlier 2 and 4 remain in place. At index 4 we get 5 instead of 1.

**A failed start does not mean that all earlier starts fail.**

## 6. How can we check a candidate without sorting it?

For a start t before s, split the window into two pieces.

| Part | Positions | At t = 2 | Requirement |
|---|---|---|---|
| Earlier prefix | t through s − 1 | [2, 4] | Already increasing |
| Overlap | s through t + k − 1 | [7, 5] | Every value exceeds 4 |

The prefix stays untouched exactly when it is increasing and its largest value `a[s-1]` is smaller than the smallest overlap value. A window ending before s cannot win because we have already ruled out unchanged windows.

## 7. Which safe start should we choose?

For every safe start the earlier prefix stays fixed. The only remaining change is sorting the overlap beginning at s.

An earlier safe start means a **shorter overlap**. Imagine sorting that shorter overlap first, then sorting the longer one. The second sort can only keep the result equal or make it smaller. It produces exactly the result of sorting the longer overlap directly. Therefore the earliest safe start is optimal.

Find the increasing run ending at `s - 1`. Scan its eligible starts from left to right. The overlap begins at s every time and only grows at its right edge. One running minimum is enough. A priority queue would store values we never need to remove.

## 8. Complete dry run

| Start | Earlier prefix | Overlap | Why accept or reject? |
|---:|---|---|---|
| 0 | [8, 6, 2, 4] | None | Changes a position before s |
| 1 | [6, 2, 4] | [7] | Prefix is not increasing |
| 2 | [2, 4] | [7, 5] | **4 < 5, safe** |
| 3 | [4] | [7, 5, 1] | 4 > 1, unsafe |
| 4 | Empty | [7, 5, 1, 3] | Safe baseline |

![The result from index 2 beats the rightmost window at index 4 by placing 5 instead of 1.](diagrams/compare.svg)

The code stops at the first safe candidate. The table includes the later candidates so we can compare them.

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> maximizeShipmentOrder(vector<int> a, int k) {
        int n = static_cast<int>(a.size());
        if (k == 1) return a;

        int run = 1;
        for (int i = 1; i < n; ++i) {
            run = (a[i - 1] < a[i]) ? run + 1 : 1;
            if (run >= k) return a;
        }

        int s = n - k;
        int best = s;
        if (s > 0) {
            // Earliest possible start of an increasing prefix ending at s-1.
            int first = s - 1;
            while (first > 0 && a[first - 1] < a[first]) --first;

            // A candidate must overlap the last window.
            first = max(first, s - k + 1);
            int next = s;
            int mn = a[s];
            for (int t = first; t < s; ++t) {
                while (next < t + k) {
                    mn = min(mn, a[next]);
                    ++next;
                }
                if (a[s - 1] < mn) {
                    best = t;
                    break;
                }
            }
        }
        sort(a.begin() + best, a.begin() + best + k);
        return a;
    }
};
```

## 10. Complexity analysis

Detecting a sorted window, finding the increasing run and expanding the overlap together take O(n) time. We sort just one window. Total time is **O(n + k log k)**. The scan uses O(1) extra space. The sort typically uses O(log k) stack space, and the by-value parameter holds the O(n) result.

## 11. Mistakes to remember

- Comparing the first element with the window maximum doesn't tell us what sorting preserves. Ascending order moves the **minimum** to the front.
- The longest increasing run alone is insufficient. A smaller value in the overlap can still move into the prefix.
- For k = 1, return the original order. For k = n, only the whole array can be sorted.
- The strict comparisons here assume a permutation. Duplicates change the tie cases.

## 12. Key takeaways

> First look for a way to leave the entire array unchanged. Otherwise protect the prefix guaranteed by the rightmost window. Among windows that protect it, sort the shortest possible overlap.

**Equivalent problem** — [AtCoder ARC165 B · Sliding Window Sort 2](https://atcoder.jp/contests/arc165/tasks/arc165_b?lang=en)
