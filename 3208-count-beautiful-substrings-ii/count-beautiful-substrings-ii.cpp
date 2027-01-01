class Solution {
    bool isVowel(char ch) {
        return ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u';
    }

    int minPeriod(int k) {
        int m = 1;
        for (int d = 2; d * d <= k; ++d) {
            int cnt = 0;
            while (k % d == 0) {
                k /= d;
                ++cnt;
            }
            if (cnt > 0) {
                int need = (cnt + 1) / 2;
                for (int i = 0; i < need; ++i) m *= d;
            }
        }
        if (k > 1) m *= k;
        return m;
    }

public:
    long long beautifulSubstrings(string s, int k) {
        int m = minPeriod(k);
        unordered_map<long long, long long> freq;

        int diff = 0;
        int vowels = 0;
        long long ans = 0;

        auto pack = [](int d, int vMod) -> long long {
            return (static_cast<long long>(d) << 32) | static_cast<unsigned int>(vMod);
        };

        freq[pack(0, 0)] = 1;

        for (char ch : s) {
            if (isVowel(ch)) {
                ++diff;
                ++vowels;
            } else {
                --diff;
            }
            int vMod = vowels % m;
            long long key = pack(diff, vMod);
            ans += freq[key];
            ++freq[key];
        }

        return ans;
    }
};