class SnapshotArray {
private:
    int snapId = 0;
    vector<vector<pair<int, int>>> history;

public:
    SnapshotArray(int length) : history(length, {{0, 0}}) {}

    void set(int index, int val) {
        auto& vec = history[index];
        if (vec.back().first == snapId) {
            vec.back().second = val;
        } else {
            vec.push_back({snapId, val});
        }
    }

    int snap() {
        return snapId++;
    }

    int get(int index, int snap_id) {
        const auto& vec = history[index];
        auto it = upper_bound(vec.begin(), vec.end(), snap_id,
                              [](int id, const pair<int, int>& entry) {
                                  return id < entry.first;
                              });
        if (it == vec.begin()) return 0;
        return prev(it)->second;
    }
};