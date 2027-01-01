#include <algorithm>
#include <array>
#include <string>
using namespace std;

class Solution {
public:
    string getSmallestBaseSegment(int segmentSize, string missingData) {
        array<int, 26> count{};
        int high = 0, distinct = 0;
        for (char c : missingData) {
            int& f = count[c - 'a'];
            if (++f == 1) ++distinct;
            high = max(high, f);
        }
        if (distinct > segmentSize) return "-1";
        if (high == 0) return string(segmentSize, 'a');

        auto slots = [&](int copies) {
            int used = 0;
            for (int f : count) used += (f + copies - 1) / copies;
            return used;
        };

        int low = 1;
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (slots(mid) <= segmentSize) high = mid;
            else low = mid + 1;
        }

        string ans(segmentSize - slots(low), 'a');
        for (int i = 0; i < 26; ++i) {
            ans.append((count[i] + low - 1) / low, char('a' + i));
        }
        return ans;
    }
};
