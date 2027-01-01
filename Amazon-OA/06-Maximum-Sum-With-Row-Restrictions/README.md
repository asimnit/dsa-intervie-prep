# Q6. Maximum Sum With Row Restrictions

## 1. Problem statement

Given a grid of nonnegative integers, choose at most `k` cells to maximize their sum. From row i you may choose at most `limits[i]` cells.

**Example** — `grid = [[9,8,2], [7,6,1], [5,4,3]]`, `limits = [1,2,1]` and `k = 3`.

![In row zero only 9 can be taken if we choose the largest. Row one can supply both 7 and 6.](diagrams/limits.svg)

The best legal sum is **9 + 7 + 6 = 22**.

## 2. How should we start thinking?

Your first idea was to put every value and its row index into a max-heap. Pop the largest remaining value. If the row still has capacity, take it and reduce that capacity.

That works. The drawback is storing the entire grid again. Can we do it with **O(k) extra space**?

## 3. Building the intuition

Focus on row 0. It contains 9, 8 and 2, but we can take only one. If an answer takes 8, we can replace it with 9. The count stays the same and the sum improves.

Therefore, values beyond a row's best allowed entries can be discarded before looking at other rows.

![Only 9, 7, 6 and 5 need to compete for the three global slots.](diagrams/local.svg)

## 4. How many values should each row keep?

Even if a row allows 100 values, a global limit of 3 means at most 3 can be useful. Set `cap = min(k, limits[i])`.

Sorting the row would let us pick its largest cap values. But we only need to identify which values survive. Their order doesn't matter.

## 5. Why use a min-heap to find the largest values?

Suppose we want the best two values and have already seen 7 and 6. When 1 arrives, the easiest decision is to discard the **smallest** of the three. A min-heap gives immediate access to that value.

![Inserting 1 temporarily exceeds the local cap. Removing 1 leaves 6 and 7.](diagrams/heap.svg)

The key line is `if (local.size() > cap) local.pop();`. The size check belongs inside the row scan.

## 6. Why do we need a second heap?

The local heap enforces the row limit. The global heap enforces the total limit. Transfer one row's survivors into the global heap before processing the next row.

![The fourth candidate 5 enters a full global heap and is immediately removed.](diagrams/global.svg)

Now we hold at most k local candidates and k global candidates, plus one temporary insertion. That's O(k) space.

## 7. Why does the two-stage selection work?

If an optimal selection contains a discarded row value, an unused survivor from that row is at least as large. Swap them without breaking either limit. Repeating this leaves an optimal answer using only survivors.

Every subset of the survivors already respects the row limits. We can safely take the largest k among them. Because the values are nonnegative, adding an available value cannot hurt.

## 8. Dry run

| Row | Local capacity | Local survivors | Global survivors | Sum |
|---|---:|---|---|---:|
| 0 | 1 | 9 | 9 | 9 |
| 1 | 2 | 6, 7 | 6, 7, 9 | 22 |
| 2 | 1 | 5 | 6, 7, 9 | 22 |

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <functional>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
    long long maxSum(vector<vector<int>>& grid, vector<int>& limits, int k) {
        if (k == 0) return 0;
        using MinHeap = priority_queue<int, vector<int>, greater<int>>;
        MinHeap global;

        for (int i = 0; i < static_cast<int>(grid.size()); ++i) {
            int cap = min(k, limits[i]);
            if (cap == 0) continue;

            MinHeap local;
            for (int value : grid[i]) {
                local.push(value);
                if (static_cast<int>(local.size()) > cap) local.pop();
            }

            while (!local.empty()) {
                global.push(local.top());
                local.pop();
                if (static_cast<int>(global.size()) > k) global.pop();
            }
        }

        long long sum = 0;
        while (!global.empty()) {
            sum += global.top();
            global.pop();
        }
        return sum;
    }
};
```

## 10. Complexity analysis

For N cells, each enters a local heap at most once and at most N candidates reach the global heap. For positive k, the time bound is **O(N log(k + 1))** and the extra space is **O(k)**. For k = 0 we return immediately.

## 11. Mistakes to remember

- Calculating the local limit without trimming the heap allows illegal selections.
- A size-k max-heap would eject the largest value when full.
- Read the wording. For **exactly k** with insufficient capacity, return −1 if the statement requires it. For **at most k**, fewer selections are valid. With negative values, skip negatives in the at-most version.

## 12. Key takeaways

> Apply each row's limit while that row is in memory. Once the local choices are safe, the global problem is a standard top-k selection.

**Practice** — [LeetCode 3462 · Maximum Sum With at Most K Elements](https://leetcode.com/problems/maximum-sum-with-at-most-k-elements/)
