class Solution {
public:
    string largestTimeFromDigits(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        string best;
        do {
            int h = arr[0] * 10 + arr[1];
            int m = arr[2] * 10 + arr[3];
            if (h < 24 && m < 60) {
                string hh = (h < 10 ? "0" : "") + to_string(h);
                string mm = (m < 10 ? "0" : "") + to_string(m);
                best = hh + ":" + mm;
            }
        } while (next_permutation(arr.begin(), arr.end()));
        return best;
    }
};