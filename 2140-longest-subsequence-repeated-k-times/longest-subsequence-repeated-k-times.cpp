class Solution {
public:
    string longestSubsequenceRepeatedK(string s, int k) {
        int freq[26] = {0};
        for (char c : s) ++freq[c - 'a'];

        string pool;
        for (int c = 25; c >= 0; --c) {
            if (freq[c] >= k) pool.push_back(static_cast<char>('a' + c));
        }

        auto check = [&](const string& sub) -> bool {
            int i = 0, reps = 0, m = static_cast<int>(sub.size());
            for (char c : s) {
                if (c == sub[i]) {
                    if (++i == m) {
                        i = 0;
                        if (++reps == k) return true;
                    }
                }
            }
            return false;
        };

        string best;
        queue<string> q;
        q.push("");
        while (!q.empty()) {
            string cur = q.front();
            q.pop();
            for (char ch : pool) {
                string nxt = cur + ch;
                if (check(nxt)) {
                    if (nxt.size() > best.size() || (nxt.size() == best.size() && nxt > best)) {
                        best = nxt;
                    }
                    q.push(nxt);
                }
            }
        }
        return best;
    }
};