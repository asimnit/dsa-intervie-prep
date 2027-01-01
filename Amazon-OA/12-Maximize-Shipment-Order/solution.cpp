#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> maximizeShipmentOrder(vector<int> a, int k) {
        int n = static_cast<int>(a.size());
        if (k == 1) return a;

        int run = 1;
        for (int i = 1; i < n; ++i) {
            run = (a[i - 1] < a[i]) ? run + 1 : 1;
            if (run >= k) return a;
        }

        int s = n - k;
        int best = s;
        if (s > 0) {
            // Earliest possible start of an increasing prefix ending at s-1.
            int first = s - 1;
            while (first > 0 && a[first - 1] < a[first]) --first;

            // A candidate must overlap the last window.
            first = max(first, s - k + 1);
            int next = s;
            int mn = a[s];
            for (int t = first; t < s; ++t) {
                while (next < t + k) {
                    mn = min(mn, a[next]);
                    ++next;
                }
                if (a[s - 1] < mn) {
                    best = t;
                    break;
                }
            }
        }
        sort(a.begin() + best, a.begin() + best + k);
        return a;
    }
};
