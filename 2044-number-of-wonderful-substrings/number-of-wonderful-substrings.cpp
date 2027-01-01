class Solution {
public:
    long long wonderfulSubstrings(string word) {
        array<long long, 1024> cnt{};
        cnt[0] = 1;
        int mask = 0;
        long long ans = 0;

        for (char c : word) {
            mask ^= (1 << (c - 'a'));
            ans += cnt[mask];
            for (int b = 0; b < 10; ++b) {
                ans += cnt[mask ^ (1 << b)];
            }
            ++cnt[mask];
        }
        return ans;
    }
};