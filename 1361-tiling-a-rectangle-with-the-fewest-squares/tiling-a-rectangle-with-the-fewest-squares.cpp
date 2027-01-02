class Solution {
public:
    int tilingRectangle(int n, int m) {
        if (n > m) swap(n, m);
        if (n == m) return 1;

        vector<int> height(n, 0);
        int best = n * m;

        auto dfs = [&](auto& self, int count) -> void {
            if (count >= best) return;

            int min_h = m + 1;
            int col = -1;
            for (int i = 0; i < n; ++i) {
                if (height[i] < min_h) {
                    min_h = height[i];
                    col = i;
                }
            }

            if (min_h == m) {
                best = count;
                return;
            }

            int max_k = min(n - col, m - min_h);
            for (int k = max_k; k >= 1; --k) {
                bool fits = true;
                for (int i = 0; i < k; ++i) {
                    if (height[col + i] != min_h) {
                        fits = false;
                        break;
                    }
                }
                if (!fits) continue;

                for (int i = 0; i < k; ++i) height[col + i] += k;
                self(self, count + 1);
                for (int i = 0; i < k; ++i) height[col + i] -= k;
            }
        };

        dfs(dfs, 0);
        return best;
    }
};