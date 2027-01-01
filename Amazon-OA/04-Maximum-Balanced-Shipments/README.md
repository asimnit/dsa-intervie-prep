# Q4. Maximum Balanced Shipments

## 1. Problem statement

Parcels are arranged in a line. A shipment is a contiguous group. It is balanced if its **last weight is strictly smaller than the largest weight in that group**.

Choose as many non-overlapping balanced shipments as possible. In the first version, parcels may remain unused.

**Example** — `[6, 3, 5, 2, 7]` gives **2**. Take `[6, 3]` and `[5, 2]`, leaving 7 unused.

![A final weight of 4 is below the earlier 6. A tie at 6 does not qualify.](diagrams/strict.svg)

## 2. How should we start thinking?

We could try every possible end of the first shipment and recursively solve the rest. A dynamic program could remember the best result for each starting position.

Before doing that, ask a simpler question. **Is there ever a benefit to waiting after a shipment becomes balanced?**

## 3. Building the intuition

Start with 6. The next parcel weighs 3, so we can close immediately. Waiting until 2 also produces a valid shipment, but it consumes the pair `[5, 2]` that could have been a second shipment.

![The two early pairs count twice. A single longer shipment counts once.](diagrams/cut.svg)

## 4. What do we need to remember?

While the current parcel is at least the running maximum, it cannot finish a balanced shipment. Update the maximum and continue.

The moment a lighter parcel arrives, close the shipment and start fresh with the next parcel. In fact, the weights before that first drop are nondecreasing, so the latest one is also their maximum.

## 5. Why is the earliest finish safe?

Imagine an optimal solution whose first shipment ends at index j. Our scan closes at i. Since the optimal shipment contains a heavier predecessor, the prefix ending at j also contains it. Therefore `i ≤ j`.

Replace the first shipment with our earlier one. All later shipments still fit. Repeating this argument on the remaining suffix proves the greedy choice is optimal.

## 6. Follow-up — What if every parcel must ship?

Now consider `[9, 1, 7, 2, 4, 3, 6]`. Greedy finds three pairs and leaves 6.

Can we just append 6 to the last pair? The resulting `[4, 3, 6]` fails. Its last element is its maximum. We need to reach further left.

![Merging the last two pairs with the leftover 6 produces two valid shipments covering the full array.](diagrams/tail.svg)

## 7. Can we avoid storing every shipment maximum?

Yes. The last parcel is fixed, so we only need the **rightmost index p with weight greater than the last weight**.

![At index 2, weight 7 is the rightmost value greater than 6. All later parcels must stay in the final shipment.](diagrams/witness.svg)

The last shipment must start at or before p. Every earlier shipment must therefore finish strictly before p. Count as many as possible in `[0, p)` using the original greedy scan. Merge any unconsumed prefix tail with p and everything after it.

That suffix is balanced because it contains the heavier parcel at p. This reaches the upper bound of **prefix count + 1**. If p doesn't exist, no full partition can work. We return 0 for that case.

## 8. Dry run

| Input | Unused allowed | All parcels required | Why? |
|---|---:|---:|---|
| [6, 3, 5, 2, 7] | 2 | 0 | Nothing is heavier than 7. |
| [9, 1, 7, 2, 4, 3, 6] | 3 | 2 | Reserve the 7 for the final 6. |
| [4, 4] | 0 | 0 | Equal weights fail. |
| [5, 2, 6, 1] | 2 | 2 | Both pairs already work. |

## 9. Complete C++ solution

Use `maxBalancedShipments` for the linked exercise and `maxBalancedAll` for the full-coverage follow-up.

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <vector>
using namespace std;

class Solution {
    // Count shipments in the half-open prefix [0, end).
    int countPrefix(const vector<int>& weight, int end) {
        int count = 0;
        for (int start = 0; start < end; ) {
            int peak = weight[start++];
            while (start < end && weight[start] >= peak) {
                peak = weight[start++];
            }
            if (start < end) {
                ++count;
                ++start;  // consume the lighter parcel
            }
        }
        return count;
    }

public:
    int maxBalancedShipments(vector<int>& weight) {
        return countPrefix(weight, static_cast<int>(weight.size()));
    }

    int maxBalancedAll(const vector<int>& weight) {
        for (int p = static_cast<int>(weight.size()) - 2; p >= 0; --p) {
            if (weight[p] > weight.back()) {
                return countPrefix(weight, p) + 1;
            }
        }
        return 0;  // no valid full partition
    }
};
```

## 10. Complexity analysis

The inner loop only advances the same cursor. Every parcel is consumed once. The optional backward scan also visits at most n parcels. Both versions use **O(n) time and O(1) extra space**.

## 11. Mistakes to remember

- Using `<=` for the closing condition accepts ties.
- Reset the maximum after a cut. Otherwise an earlier shipment may incorrectly help a later one.
- A leftover parcel is harmless only when skipping is allowed. The full-coverage version may require undoing several cuts.

## 12. Key takeaways

> Close at the earliest valid end. If coverage is mandatory, reserve the rightmost heavier parcel for the final shipment first.

**Practice with unused parcels allowed** — [LeetCode 3638 · Maximum Balanced Shipments](https://leetcode.com/problems/maximum-balanced-shipments/)
