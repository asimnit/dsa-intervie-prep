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
