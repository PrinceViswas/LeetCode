class TimeMap {
private:
    unordered_map<string, vector<pair<int, string>>> store;

public:
    TimeMap() {}

    void set(string key, string value, int timestamp) {
        store[key].push_back({timestamp, move(value)});
    }

    string get(string key, int timestamp) {
        auto it = store.find(key);
        if (it == store.end()) return "";

        const auto& vec = it->second;
        auto pos = upper_bound(vec.begin(), vec.end(), timestamp,
                               [](int t, const pair<int, string>& entry) {
                                   return t < entry.first;
                               });
        if (pos == vec.begin()) return "";
        return prev(pos)->second;
    }
};