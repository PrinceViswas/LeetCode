class Solution {
    bool isVowel(char ch) {
        return ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u';
    }

public:
    int beautifulSubstrings(string s, int k) {
        int n = s.size();
        int ans = 0;

        for (int i = 0; i < n; ++i) {
            int vowels = 0, consonants = 0;
            for (int j = i; j < n; ++j) {
                if (isVowel(s[j])) ++vowels;
                else ++consonants;

                if (vowels == consonants && (1LL * vowels * consonants) % k == 0) {
                    ++ans;
                }
            }
        }
        return ans;
    }
};