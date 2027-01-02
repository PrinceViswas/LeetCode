class SeatManager {
private:
    int nextSeat = 1;
    priority_queue<int, vector<int>, greater<int>> available;

public:
    SeatManager(int n) {}

    int reserve() {
        if (!available.empty()) {
            int seat = available.top();
            available.pop();
            return seat;
        }
        return nextSeat++;
    }

    void unreserve(int seatNumber) {
        available.push(seatNumber);
    }
};