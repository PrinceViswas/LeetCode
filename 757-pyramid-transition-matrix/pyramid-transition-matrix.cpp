class Solution {
public:
    bool pyramidTransition(string bottom, vector<string>& allowed) {
        unordered_map<string, vector<char>> mp;
        for (const string& s : allowed) {
            mp[s.substr(0, 2)].push_back(s[2]);
        }
        unordered_set<string> failed;

        auto build = [&](auto& self, const string& cur, int idx, string& next_row) -> bool {
            if (cur.size() == 1) return true;
            if (idx == static_cast<int>(cur.size()) - 1) {
                if (failed.count(next_row)) return false;
                string empty;
                if (self(self, next_row, 0, empty)) return true;
                failed.insert(next_row);
                return false;
            }
            string key = cur.substr(idx, 2);
            auto it = mp.find(key);
            if (it == mp.end()) return false;
            for (char c : it->second) {
                next_row.push_back(c);
                if (self(self, cur, idx + 1, next_row)) return true;
                next_row.pop_back();
            }
            return false;
        };

        string next_row;
        return build(build, bottom, 0, next_row);
    }
};