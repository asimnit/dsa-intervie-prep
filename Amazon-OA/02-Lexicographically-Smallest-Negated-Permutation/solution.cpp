#include <vector>
using namespace std;

class Solution {
public:
    vector<int> lexSmallestNegatedPerm(int n, long long target) {
        long long sum = 1LL * n * (n + 1) / 2;
        if (target < -sum || target > sum) return {};
        long long diff = sum - target;
        if (diff % 2 != 0) return {};

        vector<int> ans(n);
        int left = 0, right = n - 1;
        for (int x = n; x >= 1; --x) {
            if (2LL * x <= diff) {
                ans[left++] = -x;
                diff -= 2LL * x;
            } else {
                ans[right--] = x;
            }
        }
        return ans;
    }
};
