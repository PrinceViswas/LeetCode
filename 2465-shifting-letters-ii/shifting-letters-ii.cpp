class Solution {
public:
    string shiftingLetters(string s, vector<vector<int>>& shifts) {
        int n = static_cast<int>(s.size());
        vector<long long> diff(n + 1, 0);
        for (const auto& sh : shifts) {
            int delta = (sh[2] == 1) ? 1 : -1;
            diff[sh[0]] += delta;
            diff[sh[1] + 1] -= delta;
        }

        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            int shift = static_cast<int>((cur % 26 + 26) % 26);
            s[i] = static_cast<char>('a' + (s[i] - 'a' + shift) % 26);
        }
        return s;
    }
};