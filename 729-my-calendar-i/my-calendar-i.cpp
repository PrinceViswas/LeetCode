class MyCalendar {
private:
    map<int, int> booked;

public:
    MyCalendar() {}

    bool book(int startTime, int endTime) {
        auto it = booked.lower_bound(startTime);
        if (it != booked.end() && it->first < endTime) {
            return false;
        }
        if (it != booked.begin() && prev(it)->second > startTime) {
            return false;
        }
        booked[startTime] = endTime;
        return true;
    }
};