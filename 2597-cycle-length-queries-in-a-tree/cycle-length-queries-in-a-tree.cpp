class Solution {
public:
    vector<int> cycleLengthQueries(int n, vector<vector<int>>& queries) {
        vector<int> ans;
        ans.reserve(queries.size());

        for (const auto& q : queries) {
            int a = q[0];
            int b = q[1];
            int edges = 1;

            while (a != b) {
                if (a > b) {
                    a >>= 1;
                } else {
                    b >>= 1;
                }
                ++edges;
            }
            ans.push_back(edges);
        }

        return ans;
    }
};