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
