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
