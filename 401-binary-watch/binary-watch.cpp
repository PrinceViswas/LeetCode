class Solution {
public:
    vector<string> readBinaryWatch(int turnedOn) {
        vector<string> res;
        for (int h = 0; h < 12; ++h) {
            for (int m = 0; m < 60; ++m) {
                if (__builtin_popcount(static_cast<unsigned>(h)) +
                        __builtin_popcount(static_cast<unsigned>(m)) == turnedOn) {
                    string minute = (m < 10 ? "0" : "") + to_string(m);
                    res.push_back(to_string(h) + ":" + minute);
                }
            }
        }
        return res;
    }
};