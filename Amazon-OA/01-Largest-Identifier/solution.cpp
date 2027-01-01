#include <algorithm>
#include <string>
using namespace std;

class Solution {
    string best(const string& key, int l, int r) {
        if (l == r) return "";
        char high = *max_element(key.begin() + l, key.begin() + r);
        string suffix;
        int count = 0, start = l;

        // Process each gap before a maximum, then the final gap.
        for (int i = l; i <= r; ++i) {
            if (i < r && key[i] != high) continue;
            if (start < i) {
                string candidate = best(key, start, i);
                if (candidate > suffix) suffix = candidate;
            }
            if (i < r) ++count;
            start = i + 1;
        }
        return string(count, high) + suffix;
    }

public:
    string largestIdentifier(const string& key) {
        return best(key, 0, static_cast<int>(key.size()));
    }
};
