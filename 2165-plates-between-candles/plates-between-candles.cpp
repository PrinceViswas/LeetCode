class Solution {
public:
    vector<int> platesBetweenCandles(string s, vector<vector<int>>& queries) {
        int n = static_cast<int>(s.size());
        vector<int> prefPlates(n + 1, 0), leftCandle(n, -1), rightCandle(n, -1);

        int last = -1;
        for (int i = 0; i < n; ++i) {
            prefPlates[i + 1] = prefPlates[i] + (s[i] == '*' ? 1 : 0);
            if (s[i] == '|') last = i;
            leftCandle[i] = last;
        }

        int nextC = -1;
        for (int i = n - 1; i >= 0; --i) {
            if (s[i] == '|') nextC = i;
            rightCandle[i] = nextC;
        }

        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            int l = rightCandle[q[0]];
            int r = leftCandle[q[1]];
            if (l != -1 && r != -1 && l < r) {
                ans.push_back(prefPlates[r + 1] - prefPlates[l]);
            } else {
                ans.push_back(0);
            }
        }
        return ans;
    }
};