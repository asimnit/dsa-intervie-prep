# Q11. House Robber II

## 1. Problem statement

Houses form a circle. Each contains a nonnegative amount of money. You cannot select adjacent houses, including the first and last. Find the largest total you can collect.

**Example** — `[8, 2, 4, 9]` gives **12**, by taking 8 and 4.

![House 0 is adjacent to houses 1 and 3, so the values 8 and 9 cannot both be taken.](diagrams/circle.svg)

## 2. How should we start thinking?

You already know House Robber I. On a straight line, we can skip a house or take it and skip its neighbour.

Try applying that solution directly. It would happily take 8 and 9 for a total of 17. Where did it go wrong?

The line has no edge from the last house back to the first. The circle adds exactly one constraint.

## 3. Building the intuition

Let's focus on the two endpoints. If we take the first house, we must skip the last. If we skip the first, we are free to consider the last.

This suggests a useful question. **Can we remove the extra edge and reuse the solution we already understand?**

## 4. Break the circle into two straight lines

![Case A covers indices 0 through 2. Case B covers indices 1 through 3.](diagrams/split.svg)

- **A. Exclude the last house.** Solve `[0, n-2]` as a line.
- **B. Exclude the first house.** Solve `[1, n-1]` as a line.

We do not force either endpoint into the answer. For `[1, 10, 1]` the best choice skips both endpoints and takes the middle 10.

## 5. Why do these two cases cover everything?

Every valid selection skips at least one endpoint. If it skips the last, it appears in A. If it skips the first, it appears in B. Conversely, every solution from either line is legal in the circle because the missing endpoint cannot cause a conflict.

Some solutions appear in both cases. Taking the maximum handles that overlap naturally.

## 6. Rebuild the original recurrence

Let `dp[i]` be the best amount through house i for one fixed line. It doesn't require us to take house i.

- Skip i and keep `dp[i-1]`.
- Take i and add its value to `dp[i-2]`, because i − 1 is forbidden.

![At value 4, skipping gives 8 while taking gives 8 plus 4.](diagrams/choice.svg)

$$
dp[i] = \max(dp[i-1],\ dp[i-2] + nums[i])
$$

Before the line starts, both previous totals are zero.

## 7. Can we avoid a DP array?

Only two previous values appear in the formula. Keep `twoBack` and `oneBack`. Calculate the new result first, then move both variables forward.

Start each line with a fresh pair of zeroes. Passing the two endpoints avoids allocating copies of the input.

## 8. Dry run

| Line | House | Skip | Take | Best so far |
|---|---:|---:|---:|---:|
| A | 8 | 0 | 8 | 8 |
| A | 2 | 8 | 2 | 8 |
| A | 4 | 8 | 8 + 4 | **12** |
| B | 2 | 0 | 2 | 2 |
| B | 4 | 2 | 4 | 4 |
| B | 9 | 4 | 2 + 9 | **11** |

![The final states are 12 and 11, so case A wins.](diagrams/rolling.svg)

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <vector>
using namespace std;

class Solution {
    int robLine(const vector<int>& nums, int l, int r) {
        int twoBack = 0, oneBack = 0;
        for (int i = l; i <= r; ++i) {
            int current = max(oneBack, twoBack + nums[i]);
            twoBack = oneBack;
            oneBack = current;
        }
        return oneBack;
    }

public:
    int rob(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        return max(robLine(nums, 0, n - 2), robLine(nums, 1, n - 1));
    }
};
```

## 10. Complexity analysis

Two passes of length n − 1 take **O(n) time**. The two previous totals and current value use **O(1) extra space**.

## 11. Mistakes to remember

- With one house, excluding either endpoint removes the only house. Return its value directly.
- With two houses, each line contains one house. The larger value wins.
- Updating `twoBack` before computing the take option can accidentally allow adjacent houses.
- Subtracting the smaller endpoint from an invalid linear answer can miss a better replacement. Removing 8 from 17 leaves 9, but 12 is achievable.

## 12. Key takeaways

> When a circular problem differs from a familiar line problem by one edge, split into cases that remove that edge. Prove the cases cover every legal solution, then reuse the original recurrence.

**Practice** — [LeetCode 213 · House Robber II](https://leetcode.com/problems/house-robber-ii/) · [House Robber I](https://leetcode.com/problems/house-robber/)
