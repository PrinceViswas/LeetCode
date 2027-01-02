class Solution {
public:
    int closestCost(vector<int>& baseCosts, vector<int>& toppingCosts, int target) {
        int best = baseCosts[0];

        auto update = [&](int cand) {
            int d_cand = abs(cand - target);
            int d_best = abs(best - target);
            if (d_cand < d_best || (d_cand == d_best && cand < best)) {
                best = cand;
            }
        };

        auto dfs = [&](auto& self, int idx, int cur) -> void {
            update(cur);
            if (idx == static_cast<int>(toppingCosts.size())) return;
            for (int cnt = 0; cnt <= 2; ++cnt) {
                self(self, idx + 1, cur + cnt * toppingCosts[idx]);
            }
        };

        for (int base : baseCosts) {
            dfs(dfs, 0, base);
        }
        return best;
    }
};