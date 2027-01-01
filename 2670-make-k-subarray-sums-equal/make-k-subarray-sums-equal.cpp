class Solution {
public:
    long long makeSubKSumEqual(vector<int>& arr, int k) {
        int n = arr.size();
        int g = std::gcd(n, k);
        long long ops = 0;

        for (int start = 0; start < g; ++start) {
            vector<int> bucket;
            for (int i = start; i < n; i += g) {
                bucket.push_back(arr[i]);
            }
            sort(bucket.begin(), bucket.end());
            int med = bucket[bucket.size() / 2];
            for (int v : bucket) ops += llabs((long long)v - med);
        }
        return ops;
    }
};