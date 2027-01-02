class UndergroundSystem {
private:
    unordered_map<int, pair<string, int>> checkIns;      // id -> {stationName, checkInTime}
    unordered_map<string, pair<long long, int>> routes; // "start#end" -> {totalTime, count}

    static string makeKey(const string& start, const string& end) {
        return start + "#" + end;
    }

public:
    UndergroundSystem() {}

    void checkIn(int id, string stationName, int t) {
        checkIns[id] = {move(stationName), t};
    }

    void checkOut(int id, string stationName, int t) {
        auto it = checkIns.find(id);
        if (it == checkIns.end()) return;

        const string& startStation = it->second.first;
        int startTime = it->second.second;

        auto& route = routes[makeKey(startStation, stationName)];
        route.first += (t - startTime);
        route.second += 1;

        checkIns.erase(it);
    }

    double getAverageTime(string startStation, string endStation) {
        const auto& route = routes.at(makeKey(startStation, endStation));
        return static_cast<double>(route.first) / route.second;
    }
};