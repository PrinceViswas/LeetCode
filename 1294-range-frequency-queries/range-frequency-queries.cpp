class RangeFreqQuery {
private:
    unordered_map<int, vector<int>> indices;

public:
    RangeFreqQuery(vector<int>& arr) {
        for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
            indices[arr[i]].push_back(i);
        }
    }

    int query(int left, int right, int value) {
        auto it = indices.find(value);
        if (it == indices.end()) return 0;
        const auto& vec = it->second;
        auto lo = lower_bound(vec.begin(), vec.end(), left);
        auto hi = upper_bound(vec.begin(), vec.end(), right);
        return static_cast<int>(hi - lo);
    }
};