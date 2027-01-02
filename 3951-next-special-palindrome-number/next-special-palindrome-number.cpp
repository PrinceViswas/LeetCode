class Solution {
public:
    long long specialPalindrome(long long n) {
        vector<long long> specials;

        for (int mask = 1; mask < (1 << 9); ++mask) {
            int odd_cnt = 0;
            int odd_digit = 0;
            int total_len = 0;
            string half;

            for (int d = 1; d <= 9; ++d) {
                if ((mask >> (d - 1)) & 1) {
                    total_len += d;
                    if (d % 2 == 1) {
                        ++odd_cnt;
                        odd_digit = d;
                    }
                    half.append(d / 2, static_cast<char>('0' + d));
                }
            }

            if (odd_cnt > 1 || total_len > 18) continue;

            sort(half.begin(), half.end());
            do {
                string pal = half;
                if (odd_cnt == 1) {
                    pal.push_back(static_cast<char>('0' + odd_digit));
                }
                string rev_half(half.rbegin(), half.rend());
                pal += rev_half;

                unsigned long long val = stoull(pal);
                if (val <= static_cast<unsigned long long>(LLONG_MAX)) {
                    specials.push_back(static_cast<long long>(val));
                }
            } while (next_permutation(half.begin(), half.end()));
        }

        sort(specials.begin(), specials.end());
        specials.erase(unique(specials.begin(), specials.end()), specials.end());

        auto it = upper_bound(specials.begin(), specials.end(), n);
        return (it != specials.end()) ? *it : -1;
    }
};