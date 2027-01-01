class Solution {
public:
    int findTheLongestSubstring(string s) {
        vector<int> first(32, -2);
        first[0] = -1;
        int mask = 0, ans = 0;

        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            switch (s[i]) {
                case 'a': mask ^= (1 << 0); break;
                case 'e': mask ^= (1 << 1); break;
                case 'i': mask ^= (1 << 2); break;
                case 'o': mask ^= (1 << 3); break;
                case 'u': mask ^= (1 << 4); break;
                default: break;
            }
            if (first[mask] == -2) {
                first[mask] = i;
            } else {
                ans = max(ans, i - first[mask]);
            }
        }
        return ans;
    }
};