#include <algorithm>
#include <vector>
using namespace std;

class Solution {
    // Count shipments in the half-open prefix [0, end).
    int countPrefix(const vector<int>& weight, int end) {
        int count = 0;
        for (int start = 0; start < end; ) {
            int peak = weight[start++];
            while (start < end && weight[start] >= peak) {
                peak = weight[start++];
            }
            if (start < end) {
                ++count;
                ++start;  // consume the lighter parcel
            }
        }
        return count;
    }

public:
    int maxBalancedShipments(vector<int>& weight) {
        return countPrefix(weight, static_cast<int>(weight.size()));
    }

    int maxBalancedAll(const vector<int>& weight) {
        for (int p = static_cast<int>(weight.size()) - 2; p >= 0; --p) {
            if (weight[p] > weight.back()) {
                return countPrefix(weight, p) + 1;
            }
        }
        return 0;  // no valid full partition
    }
};
