#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k) {
        int m = static_cast<int>(matrix.size());
        int n = static_cast<int>(matrix[0].size());
        long long ans = LLONG_MIN;

        bool rowMajor = (m <= n);
        int outer = rowMajor ? m : n;
        int inner = rowMajor ? n : m;

        for (int top = 0; top < outer; ++top) {
            vector<long long> sums(inner, 0);
            for (int bottom = top; bottom < outer; ++bottom) {
                for (int i = 0; i < inner; ++i) {
                    sums[i] += rowMajor ? matrix[bottom][i] : matrix[i][bottom];
                }

                set<long long> prefSet;
                prefSet.insert(0);
                long long pref = 0;

                for (long long x : sums) {
                    pref += x;
                    auto it = prefSet.lower_bound(pref - k);
                    if (it != prefSet.end()) {
                        ans = max(ans, pref - *it);
                    }
                    prefSet.insert(pref);
                }
            }
        }

        return static_cast<int>(ans);
    }
};