class Solution {
public:
    string shiftingLetters(string s, vector<int>& shifts) {
        int n = static_cast<int>(s.size());
        long long suffix = 0;
        for (int i = n - 1; i >= 0; --i) {
            suffix = (suffix + shifts[i]) % 26;
            int offset = (s[i] - 'a') + static_cast<int>(suffix);
            s[i] = static_cast<char>('a' + (offset % 26));
        }
        return s;
    }
};