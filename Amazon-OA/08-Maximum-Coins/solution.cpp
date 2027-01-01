#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        sort(coins.begin(), coins.end());
        int n = static_cast<int>(coins.size());
        vector<long long> starts(n), prefix(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            const auto& v = coins[i];
            starts[i] = v[0];
            prefix[i + 1] = prefix[i] + (v[1] - starts[i] + 1) * v[2];
        }

        // Coins in all bags up to and including x.
        auto F = [&](long long x) -> long long {
            int i = static_cast<int>(
                upper_bound(starts.begin(), starts.end(), x) - starts.begin()
            ) - 1;
            if (i < 0) return 0;
            long long last = min(x, 1LL * coins[i][1]);
            return prefix[i] + (last - starts[i] + 1) * coins[i][2];
        };

        long long best = 0;
        for (const auto& v : coins) {
            long long l = v[0], r = v[1];
            best = max(best, F(l + k - 1) - F(l - 1));
            best = max(best, F(r) - F(r - k));
        }
        return best;
    }
};
