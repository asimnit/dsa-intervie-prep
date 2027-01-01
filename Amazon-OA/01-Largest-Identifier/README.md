# Q1. Lexicographically Largest Identifier

## 1. Problem statement

You have a lowercase key. Pick any letter, append it to your identifier, and split the remaining key at that position. Keep **either the left side or the right side**. The other side disappears permanently. Repeat until the range is empty.

What is the lexicographically largest identifier you can build? Assume up to 100,000 letters.

**Example** — `bzaczdb` gives `zzdb`. Pick the first z, keep `aczdb`, then pick its z and keep `db`. Take d followed by b.

## 2. How should we start thinking?

Try every position and both possible sides. For each choice, append the best result from the surviving side. Even a short key produces many repeated decisions.

Before we explore all of them, can we decide the first character?

![Picking z leaves a choice between b and a. Keeping b gives zb.](diagrams/one-choice.svg)

## 3. Building the intuition

Compare `za` with `byyyyy`. The first character settles the comparison immediately. Length only breaks a tie when one string is a prefix of the other.

The first pick must therefore be the largest available letter. In C++, for a range that includes both ends, that letter is `*max_element(key.begin() + l, key.begin() + r + 1)`.

But if the largest letter occurs twice, **which copy should we pick, and which side should we keep?**

## 4. Can we collect every copy of the maximum?

Yes. Pick the leftmost maximum and keep everything to its right. Repeat while another maximum exists. No smaller letter can improve that prefix.

For `bzaczdb`, any result that starts with `zz` beats every result that starts with `z` followed by a smaller letter.

![The two z letters separate b, ac and db.](diagrams/gaps.svg)

## 5. What remains after taking both z letters?

Imagine that we want to save the middle gap `ac`. Pick the first z and keep the right side. Then pick the second z and keep the left side. We have written `zz` and saved exactly `ac`.

The same idea works for any gap. Remove maxima to its left from left to right, always looking towards the gap. Remove those to its right in reverse order, again keeping the gap.

## 6. How do we choose the best gap?

Each gap is a smaller version of the original problem. For `ac`, pick c first and keep a. Its best ending is `ca`.

![The best endings b, ca and db give zzb, zzca and zzdb. The third wins.](diagrams/compare.svg)

Compare the **best identifiers** from the gaps. Comparing the raw substrings could hide a large letter near the end.

## 7. How do we avoid scanning the same range repeatedly?

Scan once for the maximum, then once to split around **all** its occurrences. Recurse on the gaps. Every child has a strictly smaller maximum. There are only 26 lowercase letters.

The code uses half-open ranges `[l, r)`, so `r` already points just past the last character.

## 8. Why is the choice optimal?

An optimal answer begins with all copies of the maximum. After those picks, the surviving range cannot cross any removed maximum. It fits inside a single gap. Every full gap is reachable, and starting with that full gap allows any first pick from a smaller range inside it. Choosing the best gap therefore covers every possible optimal ending.

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <string>
using namespace std;

class Solution {
    string best(const string& key, int l, int r) {
        if (l == r) return "";
        char high = *max_element(key.begin() + l, key.begin() + r);
        string suffix;
        int count = 0, start = l;

        // Process each gap before a maximum, then the final gap.
        for (int i = l; i <= r; ++i) {
            if (i < r && key[i] != high) continue;
            if (start < i) {
                string candidate = best(key, start, i);
                if (candidate > suffix) suffix = candidate;
            }
            if (i < r) ++count;
            start = i + 1;
        }
        return string(count, high) + suffix;
    }

public:
    string largestIdentifier(const string& key) {
        return best(key, 0, static_cast<int>(key.size()));
    }
};
```

### Dry run

![Pick z at 1, z at 4, d at 5 and b at 6. The final identifier is zzdb.](diagrams/moves.svg)

## 10. Complexity analysis

Disjoint gaps at one depth contain at most n characters in total. Scans, comparisons and string copies cost O(n) per depth. Time is **O(26n)**, linear for this alphabet. Live strings use **O(n)** space, with at most 26 nonempty recursion levels.

## 11. Mistakes to remember

- Keeping the longer side can fail. In `aaazb`, `zb` beats `zaaa`.
- Choosing only the first maximum and always keeping the right side loses the best ending of `bza`.
- For `zzzz`, every gap is empty. Return all four z letters.

## 12. Key takeaways

> Fix the largest possible prefix first. Once all maximum letters are gone, only one gap can survive.

**Practice** — [FastPrep · Largest Identifier](https://www.fastprep.io/problems/amazon-lexicographically-largest-identifier)
