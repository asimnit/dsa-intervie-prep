# Q3. Find Security Level

## 1. Problem statement

Given an array of positive process IDs and a positive integer `k`, count the nonempty contiguous subarrays whose **sum modulo k equals their length**.

**Example** — `pid = [1, 2, 3, 4]`, `k = 3`. The answer is **3**.

| Subarray | Sum | Remainder | Length |
|---|---:|---:|---:|
| [1] | 1 | 1 | 1 |
| [2, 3] | 5 | 2 | 2 |
| [4] | 4 | 1 | 1 |

## 2. How should we start thinking?

Fix a start, extend the end and update the sum. This takes O(n²) time in the worst case. A prefix array makes each sum cheap, but we still have too many pairs of boundaries.

Can we look at one right boundary and immediately know **how many starts work**?

## 3. Building the intuition

Let `P[i]` be the sum of the first i elements. Then `P[0] = 0`. Use the half-open range `[l, r)` so the sum is `P[r] - P[l]` and the length is `r - l`.

![The range from boundary 1 to boundary 3 contains 2 and 3. Its sum is 6 minus 1 and length is 3 minus 1.](diagrams/boundaries.svg)

For inclusive element indices i through j, the same rule is `P[j + 1] - P[i]`.

## 4. How can we make the two boundaries independent?

A valid range satisfies `(P[r] - P[l]) % k == r - l`. Subtract its length from its sum. The result must be divisible by k.

$$
(P[r]-P[l])-(r-l)=(P[r]-r)-(P[l]-l)
$$

Two numbers differ by a multiple of k exactly when their remainders match. Give each boundary one key, `(P[i] - i) mod k`.

![The keys at boundaries 0, 1, 3 and 4 are identical. Boundary 2 has key 1.](diagrams/keys.svg)

## 5. Why aren't equal keys enough?

Look at `[1, 2, 3]`. Its sum is 6 and its length is 3. The difference is divisible by 3, yet `6 % 3 = 0`. The required answer would be 3.

A remainder can only be 0 through `k - 1`. So a valid nonempty subarray must also satisfy **1 ≤ length < k**.

![When r is 3 and k is 3, only boundaries 1 and 2 are eligible. Only 1 has the matching key.](diagrams/expiry.svg)

## 6. Why does `freq[0] = 1` work?

Before reading anything we have exactly one boundary, index 0. Both its sum and its length are zero. Its key is zero.

When we process the first element 1, its boundary also has key 0. The stored occurrence gives us the subarray `[1]`. Without that initial entry we would miss every valid range starting at the first element.

## 7. What should the map contain?

Just before counting at r, keep the keys of boundaries from `max(0, r - k + 1)` through `r - 1`. Multiple starts can have the same key, so we store frequencies.

![Expire r minus k first, count matching earlier boundaries, then insert r.](diagrams/order.svg)

## 8. Dry run

| r | Key | Expired index | Eligible starts | Matching starts | Running count |
|---:|---:|---:|---|---|---:|
| 1 | 0 | — | 0 | 0 | 1 |
| 2 | 1 | — | 0, 1 | — | 1 |
| 3 | 0 | 0 | 1, 2 | 1 | 2 |
| 4 | 0 | 1 | 2, 3 | 3 | 3 |

The window enforces the length rule. The key enforces divisibility. Together they give the original equality.

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
    long long findSecurityLevel(vector<int>& pid, int k) {
        int n = static_cast<int>(pid.size());
        vector<int> key(n + 1, 0);
        unordered_map<int, int> freq;
        freq[0] = 1;
        long long prefix = 0, ans = 0;

        for (int r = 1; r <= n; ++r) {
            prefix += pid[r - 1];
            key[r] = ((prefix - r) % k + k) % k;

            if (r >= k) {
                int old = key[r - k];
                if (--freq[old] == 0) freq.erase(old);
            }
            ans += freq[key[r]];
            ++freq[key[r]];
        }
        return ans;
    }
};
```

## 10. Complexity analysis

Each boundary enters the map once and expires at most once. Hash operations take constant time on average, giving **O(n) expected time**. The key array uses **O(n) space**. A circular buffer can reduce it to O(min(n, k)).

## 11. Mistakes to remember

- In C++, `((value % k) + k) % k` normalizes a possibly negative remainder. Positive IDs make `P[i] - i` nonnegative here, but the normalized expression also handles zero IDs.
- A 64-bit answer doesn't protect a 32-bit prefix sum. Use `long long` for both.
- For `k = 1` the remainder is always zero. The window expires every previous boundary, so the answer is zero.

## 12. Key takeaways

> Turn a pair of boundaries into equal keys, then ask which boundaries are still eligible. A matching key alone can overcount.

**Equivalent problem** — [AtCoder ABC146 E · Rem of Sum is Num](https://atcoder.jp/contests/abc146/tasks/abc146_e?lang=en)
