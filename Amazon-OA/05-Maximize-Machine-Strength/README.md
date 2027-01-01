# Q5. Maximize Machine Strength

## 1. Problem statement

Each machine contains at least two power units. Its strength is the smallest power value it holds. A machine may send at most one of its original units to another machine. It may receive any number of units. All transfers happen together.

What is the largest possible sum of machine strengths?

**Example** — A = `[1, 8, 10]`, B = `[3, 4, 9]`, C = `[2, 7, 11]`. The starting strength is 1 + 3 + 2 = 6. We can reach **16**.

## 2. How should we start thinking?

For each machine, we could try every possible unit and every destination. But which outgoing unit can actually improve a machine's minimum?

Removing 10 from A leaves `[1, 8]`. Removing 8 leaves `[1, 10]`. In both cases the strength is still 1. Only removing 1 can raise it.

## 3. Building the intuition

If we remove the smallest value from a row, its **second smallest** becomes the new minimum. Since we can remove only one unit, that is the highest the row can reach.

![The rows have minima 1, 3, 2 and second minima 8, 4, 7.](diagrams/minima.svg)

If every machine could reach its second minimum, our total would be 8 + 4 + 7 = 19. Can we actually achieve 19?

## 4. Where does the global minimum go?

The unit with value 1 cannot disappear. Whichever machine holds it at the end has strength exactly 1.

Once that machine contains 1, adding 2 or 3 cannot reduce its strength any further. We can send all the unwanted minima to this same receiver.

![A and C send 1 and 2 to B. A rises to 8, B falls to 1 and C rises to 7.](diagrams/transfer.svg)

## 5. Which machine should receive everything?

Every choice forces one machine's strength down to 1. We want to sacrifice the smallest possible **second minimum**.

![Receiving at A gives 12, B gives 16 and C gives 13.](diagrams/cost.svg)

B is the best receiver because its second minimum is 4. A currently holds the global minimum, yet keeping that 1 at A would waste A's opportunity to reach 8.

## 6. Why does the formula always work?

Let j be the machine holding a global minimum in any final arrangement. Its strength is fixed. Every other row can reach at most its original second minimum because at least one of its two smallest original units remains.

So even the best arrangement cannot exceed

$$
\sum_i second_i - \min_i(second_i) + globalMin
$$

Choose the row with the smallest second minimum as receiver. Leave its own units in place and send it one minimum from every other row. The receiver now contains a global minimum, even if it already held one. Every donor reaches its second minimum. We have achieved the upper bound.

## 7. Why sort when we only need two values?

A single pass is enough. Maintain `first` and `second`. When a new smallest arrives, move the previous smallest to second place before replacing it.

![Reading 8, 1, 10, 1 produces two minima both equal to 1.](diagrams/scan.svg)

A duplicate is a separate unit. For `[1, 1, 10]`, removing one 1 still leaves a 1.

## 8. Dry run

| Row processed | First | Second | Global min | Smallest second | Sum of seconds |
|---|---:|---:|---:|---:|---:|
| A | 1 | 8 | 1 | 8 | 8 |
| B | 3 | 4 | 1 | 4 | 12 |
| C | 2 | 7 | 1 | 4 | 19 |

Answer = **19 − 4 + 1 = 16**.

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <climits>
#include <vector>
using namespace std;

class Solution {
public:
    long long maximizeStrength(const vector<vector<int>>& machines) {
        int globalMin = INT_MAX, smallestSecond = INT_MAX;
        long long sumSecond = 0;
        for (const auto& row : machines) {
            int first = INT_MAX, second = INT_MAX;
            for (int x : row) {
                if (x < first) {
                    second = first;
                    first = x;
                } else if (x < second) {
                    second = x;
                }
            }
            globalMin = min(globalMin, first);
            smallestSecond = min(smallestSecond, second);
            sumSecond += second;
        }
        return sumSecond - smallestSecond + globalMin;
    }
};
```

## 10. Complexity analysis

For N units across all machines, we inspect every value once. This gives **O(N) time and O(1) extra space**. No per-row sorting or separate array of minima is needed.

## 11. Mistakes to remember

- Picking the row with the smallest first value can sacrifice a large second value.
- Looking for the second *distinct* minimum fails on repeated values.
- With one machine there are no transfers. Its second minimum cancels out, leaving the original minimum.

## 12. Key takeaways

> First find each row's best possible strength. Then account for the one unavoidable global minimum. Give up the cheapest second minimum and construct the transfers that achieve the bound.

**Equivalent problem** — [Codeforces 1859B · Olya and Game with Arrays](https://codeforces.com/problemset/problem/1859/B)
