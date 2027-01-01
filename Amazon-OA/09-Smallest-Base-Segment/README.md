# Q9. Smallest Base Segment

## 1. Problem statement

Create a lowercase string of exactly `segmentSize` characters. We can repeat this same string until the result contains at least the required count of each letter in `missingData`. Letter order in the recovered data does not matter. Extra letters are allowed.

First minimize the number of copies. Among solutions using that many copies, return the lexicographically smallest base string. Return `"-1"` if no string works.

**Example** — `segmentSize = 5`, `missingData = "bbbbbbcccccc"`. The answer is **`"abbcc"`**.

![Each base segment has five slots to help reconstruct six b letters and six c letters.](diagrams/requirements.svg)

## 2. How should we start thinking?

Your first idea was to record which characters occur. That gives us a quick impossibility check. A missing character cannot appear by repeating the same segment. If we need three distinct letters but have only two slots, we are stuck.

However, presence alone cannot tell us whether to reserve one b or two. We need frequencies.

## 3. Building the intuition

Designing the smallest segment directly involves deciding how many copies and how many letters of each kind to use at the same time.

Let's fix one decision. **Suppose we have exactly three copies. How many b letters must each segment contain?**

![One b per copy gives three. Two per copy give the required six.](diagrams/ceil.svg)

## 4. Why do we need ceiling division?

If a letter appears f times in the input and we place x copies of that letter in one segment, then r segments supply `r × x` occurrences.

To reach f, the smallest x is `ceil(f / r)`. For example, seven occurrences across three copies require three per copy. Two would only supply six.

In C++ for nonnegative frequencies and positive r, use `(f + r - 1) / r`. Add these requirements across all 26 letters.

## 5. Why binary search?

More copies never require more slots per segment. Once the required slots fit, they continue to fit.

![With one through six copies the slot counts are 12, 6, 4, 4, 4, 2. The first feasible count is three.](diagrams/feasible.svg)

This is why checking `required == segmentSize` misses the answer. The requirement jumps from 6 to 4. **A spare slot is legal.**

## 6. Where do we start and stop?

The lower bound is one copy. The highest frequency is a safe upper bound because one slot per required letter will then suffice. We already checked that those letters fit.

- If `slots(mid) > segmentSize`, try more copies.
- Otherwise mid is possible. Keep it as the upper bound and look for a smaller feasible count.

Even an exact fit can occur at multiple copy counts. Breaking on equality can stop too early.

## 7. How do we break ties?

At three copies, the required letters are `bbcc`. We have one spare position. Adding a is allowed because the requirement is “at least”.

![The extra a fills the fifth slot. Sorting yields abbcc.](diagrams/padding.svg)

Every valid segment must include those minimum counts. Replacing any optional letter by a can only improve or preserve the sorted answer. Writing the characters alphabetically gives the smallest arrangement of that multiset.

## 8. Dry run

| Low | High | Mid | Required slots | Decision |
|---:|---:|---:|---:|---|
| 1 | 6 | 3 | 4 | Keep 3, search left |
| 1 | 3 | 2 | 6 | Raise low to 3 |

We stop at 3. Two copies of `abbcc` supply only four b letters and four c letters. Three supply exactly six of each.

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <array>
#include <string>
using namespace std;

class Solution {
public:
    string getSmallestBaseSegment(int segmentSize, string missingData) {
        array<int, 26> count{};
        int high = 0, distinct = 0;
        for (char c : missingData) {
            int& f = count[c - 'a'];
            if (++f == 1) ++distinct;
            high = max(high, f);
        }
        if (distinct > segmentSize) return "-1";
        if (high == 0) return string(segmentSize, 'a');

        auto slots = [&](int copies) {
            int used = 0;
            for (int f : count) used += (f + copies - 1) / copies;
            return used;
        };

        int low = 1;
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (slots(mid) <= segmentSize) high = mid;
            else low = mid + 1;
        }

        string ans(segmentSize - slots(low), 'a');
        for (int i = 0; i < 26; ++i) {
            ans.append((count[i] + low - 1) / low, char('a' + i));
        }
        return ans;
    }
};
```

## 10. Complexity analysis

Let n be the input length, F the highest frequency and m the output size. Counting takes O(n), binary search takes O(26 log(F + 1)), and construction takes O(m). Auxiliary space is **O(26)** excluding input and output.

## 11. Mistakes to remember

- `found[26]` can check distinctness but loses multiplicity.
- A segment must have exactly m letters even when fewer slots suffice.
- `segmentSize = 2` and `missingData = "abc"` are impossible. No amount of repetition introduces a third letter.

## 12. Key takeaways

> Guess the number of copies, use ceiling division to price each letter in slots, then find the first copy count that fits. Only then resolve the alphabetical tie.

**Practice** — [FastPrep · Get Smallest Base Segment](https://www.fastprep.io/problems/amazon-get-smallest-base-segment)
