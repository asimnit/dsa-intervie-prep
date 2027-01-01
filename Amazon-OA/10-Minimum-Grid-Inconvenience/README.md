# Q10. Minimum Grid Inconvenience

## 1. Problem statement

A rectangular grid contains delivery centres (1) and houses (0). In one step you may move horizontally, vertically or diagonally. There are no obstacles.

A house's inconvenience is the distance to its nearest centre. You may convert **at most one** house into a centre. Minimize the largest remaining distance.

**Example** — In a 3 × 5 grid, the only centre is at `(1, 0)`. The answer is **1**. We use zero-based coordinates throughout.

## 2. How should we start thinking?

Try putting a centre on every empty cell. For each choice, compute the nearest-centre distances with breadth-first search (BFS). There are up to nm choices and each BFS visits nm cells. That's O((nm)²).

What stays the same while we move the new centre? Every house's distance to the **existing** centres.

## 3. Building the intuition

Put every existing centre in the same BFS queue with distance zero. Expand in all eight directions. The first wave reaches all cells at distance 1 from any centre. The next reaches distance 2, and so on.

![The distance from (1,0) to (0,1) is one diagonal step. Every cell in column four is four steps away.](diagrams/distances.svg)

We have now done all the BFS work. Adding a centre can only improve the distances we calculated.

## 4. What if someone gave us the answer?

Suppose we want every house to be within **d = 1** step of some centre. Which houses still need help?

![Only columns 2 through 4 need the new centre. All three rows contain uncovered cells.](diagrams/uncovered.svg)

Ignore houses already close enough. The remaining houses must all be served by **one new centre**. This changes the question from finding the best position to deciding whether any position works.

## 5. Why is the reachable area a square?

To travel two rows and three columns, take two diagonal steps and one horizontal step. The distance is `max(2, 3) = 3`.

In general we can cover both coordinate differences together until one runs out. This is called Chebyshev distance. A centre at `(r, c)` covers every cell whose row and column each differ by at most d.

## 6. Why do we only need four extremes?

Let the uncovered rows run from `rmin` to `rmax`. To reach the bottommost house the centre needs `r ≥ rmax - d`. To reach the topmost it needs `r ≤ rmin + d`.

A row satisfying both exists exactly when `rmax - rmin ≤ 2d`. Apply the same argument to the columns.

![The extreme rows 0 and 2 force row 1. The extreme columns 2 and 4 force column 3.](diagrams/box.svg)

These conditions are sufficient too. Choose the integer midpoint of each span, rounding down. Both coordinates are in the grid, and every uncovered house is within d. If uncovered houses exist, this position cannot be an existing centre, since it would already cover them.

## 7. Why binary search?

If a particular position works at distance d, it also works at d + 1. Search for the smallest distance that passes both span checks.

If no houses need help, return true immediately. If there were no centres initially, every distance remains −1. All cells then belong to the uncovered group.

## 8. Dry run

| Trial d | Uncovered columns | Row span | Column span | Can one centre help? |
|---:|---|---:|---:|---|
| 2 | 3 to 4 | 2 | 1 | Yes, both spans ≤ 4 |
| 1 | 2 to 4 | 2 | 2 | Yes, both spans ≤ 2 |
| 0 | 0 to 4 | 2 | 4 | No, both spans must be zero |

![With centres at (1,0) and (1,3), every other cell has distance one.](diagrams/after.svg)

## 9. Complete C++ solution

[Open solution.cpp](solution.cpp)

```cpp
#include <algorithm>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int minimum_inconvenience(const vector<vector<int>>& grid) {
        int n = static_cast<int>(grid.size());
        int m = static_cast<int>(grid[0].size());
        vector<vector<int>> dist(n, vector<int>(m, -1));
        queue<pair<int, int>> q;
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < m; ++c) {
                if (grid[r][c] == 1) {
                    dist[r][c] = 0;
                    q.push({r, c});
                }
            }
        }

        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    int x = r + dr, y = c + dc;
                    if (x < 0 || x >= n || y < 0 || y >= m) continue;
                    if (dist[x][y] != -1) continue;
                    dist[x][y] = dist[r][c] + 1;
                    q.push({x, y});
                }
            }
        }

        auto canDo = [&](int d) {
            int rmin = n, rmax = -1, cmin = m, cmax = -1;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < m; ++c) {
                    if (dist[r][c] != -1 && dist[r][c] <= d) continue;
                    rmin = min(rmin, r);
                    rmax = max(rmax, r);
                    cmin = min(cmin, c);
                    cmax = max(cmax, c);
                }
            }
            if (rmax == -1) return true;
            return rmax - rmin <= 2 * d && cmax - cmin <= 2 * d;
        };

        int low = 0, high = max(n, m) - 1;
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (canDo(mid)) high = mid;
            else low = mid + 1;
        }
        return low;
    }
};
```

## 10. Complexity analysis

BFS takes O(nm). Each feasibility check scans all cells, and the answer lies between 0 and `max(n, m) - 1`. Time is **O(nm log(max(n, m) + 1))**. The queue and distance matrix use **O(nm) space**.

## 11. Mistakes to remember

- Four-direction movement produces a different distance. The same square check would fail there.
- A distance of −1 means unreachable, so never treat it as already close enough.
- In a grid with one empty cell and no centres we can convert that cell. The answer is 0.

## 12. Key takeaways

> Compute existing coverage once. For a guessed distance, collect only the houses still too far away. One new centre works if their bounding box fits inside its coverage square.

**Practice** — [PracHub · Place One Delivery Center](https://prachub.com/coding-questions/place-one-delivery-center-to-minimize-the-worst-chebyshev-distance)
