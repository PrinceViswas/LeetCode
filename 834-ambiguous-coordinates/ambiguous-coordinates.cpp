class Solution {
public:
    vector<string> ambiguousCoordinates(string s) {
        string core = s.substr(1, s.size() - 2);
        vector<string> res;

        auto gen = [](const string& part) -> vector<string> {
            int n = static_cast<int>(part.size());
            vector<string> out;
            if (n == 1 || part[0] != '0') out.push_back(part);
            for (int i = 1; i < n; ++i) {
                string left = part.substr(0, i);
                string right = part.substr(i);
                if (left.size() > 1 && left[0] == '0') continue;
                if (right.back() == '0') continue;
                out.push_back(left + "." + right);
            }
            return out;
        };

        for (int i = 1; i < static_cast<int>(core.size()); ++i) {
            auto lefts = gen(core.substr(0, i));
            auto rights = gen(core.substr(i));
            for (const auto& l : lefts) {
                for (const auto& r : rights) {
                    res.push_back("(" + l + ", " + r + ")");
                }
            }
        }
        return res;
    }
};