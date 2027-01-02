class Solution {
public:
    int numTilePossibilities(string tiles) {
        int freq[26] = {0};
        for (char c : tiles) ++freq[c - 'A'];

        auto dfs = [&](auto& self) -> int {
            int total = 0;
            for (int i = 0; i < 26; ++i) {
                if (freq[i] == 0) continue;
                ++total;
                --freq[i];
                total += self(self);
                ++freq[i];
            }
            return total;
        };

        return dfs(dfs);
    }
};