class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> res;
        vector<string> parts;

        auto dfs = [&](auto& self, int start) -> void {
            if (parts.size() == 4) {
                if (start == static_cast<int>(s.size())) {
                    res.push_back(parts[0] + "." + parts[1] + "." + parts[2] + "." + parts[3]);
                }
                return;
            }
            int remaining_chars = static_cast<int>(s.size()) - start;
            int remaining_parts = 4 - static_cast<int>(parts.size());
            if (remaining_chars < remaining_parts || remaining_chars > remaining_parts * 3) return;

            for (int len = 1; len <= 3 && start + len <= static_cast<int>(s.size()); ++len) {
                string seg = s.substr(start, len);
                if (seg.size() > 1 && seg[0] == '0') break;
                if (stoi(seg) > 255) break;
                parts.push_back(seg);
                self(self, start + len);
                parts.pop_back();
            }
        };

        dfs(dfs, 0);
        return res;
    }
};