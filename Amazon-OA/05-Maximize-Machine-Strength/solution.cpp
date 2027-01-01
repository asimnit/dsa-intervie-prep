#include <algorithm>
#include <climits>
#include <vector>
using namespace std;

class Solution {
public:
    long long maximizeStrength(const vector<vector<int>>& machines) {
        int globalMin = INT_MAX, smallestSecond = INT_MAX;
        long long sumSecond = 0;
        for (const auto& row : machines) {
            int first = INT_MAX, second = INT_MAX;
            for (int x : row) {
                if (x < first) {
                    second = first;
                    first = x;
                } else if (x < second) {
                    second = x;
                }
            }
            globalMin = min(globalMin, first);
            smallestSecond = min(smallestSecond, second);
            sumSecond += second;
        }
        return sumSecond - smallestSecond + globalMin;
    }
};
