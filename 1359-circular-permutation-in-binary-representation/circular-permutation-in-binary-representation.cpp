class Solution {
public:
    vector<int> circularPermutation(int n, int start) {
        int total = 1 << n;
        vector<int> res(total);
        int offset = 0;
        for (int i = 0; i < total; ++i) {
            int g = i ^ (i >> 1);
            res[i] = g;
            if (g == start) offset = i;
        }
        rotate(res.begin(), res.begin() + offset, res.end());
        return res;
    }
};