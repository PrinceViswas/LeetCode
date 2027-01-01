class Solution {
public:
    int countHighestScoreNodes(vector<int>& parents) {
        int n = static_cast<int>(parents.size());
        vector<vector<int>> children(n);
        for (int i = 1; i < n; ++i) {
            children[parents[i]].push_back(i);
        }

        vector<int> sz(n, 1);
        auto dfsSize = [&](auto& self, int u) -> int {
            int total = 1;
            for (int v : children[u]) {
                total += self(self, v);
            }
            return sz[u] = total;
        };
        dfsSize(dfsSize, 0);

        long long bestScore = 0;
        int bestCount = 0;
        for (int u = 0; u < n; ++u) {
            long long score = 1;
            for (int v : children[u]) {
                score *= sz[v];
            }
            int rest = n - sz[u];
            if (rest > 0) score *= rest;

            if (score > bestScore) {
                bestScore = score;
                bestCount = 1;
            } else if (score == bestScore) {
                ++bestCount;
            }
        }
        return bestCount;
    }
};