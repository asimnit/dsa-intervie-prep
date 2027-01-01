#include <algorithm>
#include <vector>
using namespace std;

class Solution {
    int robLine(const vector<int>& nums, int l, int r) {
        int twoBack = 0, oneBack = 0;
        for (int i = l; i <= r; ++i) {
            int current = max(oneBack, twoBack + nums[i]);
            twoBack = oneBack;
            oneBack = current;
        }
        return oneBack;
    }

public:
    int rob(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        return max(robLine(nums, 0, n - 2), robLine(nums, 1, n - 1));
    }
};
