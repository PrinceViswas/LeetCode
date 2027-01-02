class Solution {
public:
    vector<string> removeInvalidParentheses(string s) {
        int remove_left = 0, remove_right = 0;
        for (char c : s) {
            if (c == '(') {
                ++remove_left;
            } else if (c == ')') {
                if (remove_left > 0) --remove_left;
                else ++remove_right;
            }
        }

        vector<string> res;
        auto dfs = [&](auto& self, int start, int open_cnt, int rem_l, int rem_r, string& path) -> void {
            if (open_cnt < 0) return;
            if (rem_l == 0 && rem_r == 0 && start == static_cast<int>(s.size())) {
                if (open_cnt == 0) res.push_back(path);
                return;
            }
            if (start == static_cast<int>(s.size())) return;

            char c = s[start];
            // Option 1: delete '(' or ')'
            if (c == '(' && rem_l > 0 && (start == 0 || s[start - 1] != '(' || rem_l == remove_left)) {
                // Better: deduplicate deletions using a set per depth or index check below
            }

            // Standard safe backtracking with per-depth deduplication:
            // Keep current char
            path.push_back(c);
            int delta = (c == '(') ? 1 : (c == ')' ? -1 : 0);
            self(self, start + 1, open_cnt + delta, rem_l, rem_r, path);
            path.pop_back();

            // Delete current char if it's '(' or ')'
            if (c == '(' && rem_l > 0) {
                self(self, start + 1, open_cnt, rem_l - 1, rem_r, path);
            } else if (c == ')' && rem_r > 0) {
                self(self, start + 1, open_cnt, rem_l, rem_r - 1, path);
            }
        };

        // Deduplicate identical strings if needed (or use BFS / seen set)
        string path;
        unordered_set<string> unique_res;
        auto dfs_dedup = [&](auto& self, int idx, int rem_l, int rem_r, int balance, string& cur) -> void {
            if (balance < 0) return;
            if (idx == static_cast<int>(s.size())) {
                if (rem_l == 0 && rem_r == 0 && balance == 0) {
                    unique_res.insert(cur);
                }
                return;
            }

            char c = s[idx];
            if (c == '(' && rem_l > 0) {
                self(self, idx + 1, rem_l - 1, rem_r, balance, cur);
            }
            if (c == ')' && rem_r > 0) {
                self(self, idx + 1, rem_l, rem_r - 1, balance, cur);
            }

            cur.push_back(c);
            if (c == '(') self(self, idx + 1, rem_l, rem_r, balance + 1, cur);
            else if (c == ')') self(self, idx + 1, rem_l, rem_r, balance - 1, cur);
            else self(self, idx + 1, rem_l, rem_r, balance, cur);
            cur.pop_back();
        };

        dfs_dedup(dfs_dedup, 0, remove_left, remove_right, 0, path);
        res.assign(unique_res.begin(), unique_res.end());
        return res;
    }
};