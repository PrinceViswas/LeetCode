class Solution {
public:
    vector<int> maximumBobPoints(int numArrows, vector<int>& aliceArrows) {
        vector<int> best_bob(12, 0), cur_bob(12, 0);
        int best_score = 0;

        auto dfs = [&](auto& self, int idx, int arrows_left, int score) -> void {
            if (idx < 0) {
                if (score > best_score) {
                    best_score = score;
                    best_bob = cur_bob;
                    best_bob[0] += arrows_left;
                }
                return;
            }
            // Skip section idx
            self(self, idx - 1, arrows_left, score);
            // Win section idx
            int need = aliceArrows[idx] + 1;
            if (arrows_left >= need) {
                cur_bob[idx] = need;
                self(self, idx - 1, arrows_left - need, score + idx);
                cur_bob[idx] = 0;
            }
        };

        dfs(dfs, 11, numArrows, 0);
        return best_bob;
    }
};