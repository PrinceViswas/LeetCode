class MyCalendarThree {
    map<int, int> delta;
public:
    MyCalendarThree() {}

    int book(int startTime, int endTime) {
        ++delta[startTime];
        --delta[endTime];
        int active = 0, best = 0;
        for (const auto& [pos, d] : delta) {
            active += d;
            best = max(best, active);
        }
        return best;
    }
};