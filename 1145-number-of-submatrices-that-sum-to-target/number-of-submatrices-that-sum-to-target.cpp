class Solution {
public:
    int numSubmatrixSumTarget(vector<vector<int>>& matrix, int target) {
        int m = static_cast<int>(matrix.size());
        int n = static_cast<int>(matrix[0].size());
        int ans = 0;

        for (int top = 0; top < m; ++top) {
            vector<long long> colSum(n, 0);
            for (int bottom = top; bottom < m; ++bottom) {
                for (int c = 0; c < n; ++c) {
                    colSum[c] += matrix[bottom][c];
                }
                unordered_map<long long, int> freq;
                freq[0] = 1;
                long long pref = 0;
                for (int c = 0; c < n; ++c) {
                    pref += colSum[c];
                    auto it = freq.find(pref - target);
                    if (it != freq.end()) ans += it->second;
                    ++freq[pref];
                }
            }
        }
        return ans;
    }
};