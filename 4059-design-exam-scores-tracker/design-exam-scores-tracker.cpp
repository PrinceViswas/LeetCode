class ExamTracker {
private:
    vector<int> times;
    vector<long long> prefix; // prefix[i] = sum of scores for times[0 .. i-1]

public:
    ExamTracker() {
        prefix.push_back(0);
    }

    void record(int time, int score) {
        times.push_back(time);
        prefix.push_back(prefix.back() + score);
    }

    long long totalScore(int startTime, int endTime) {
        auto itL = lower_bound(times.begin(), times.end(), startTime);
        auto itR = upper_bound(times.begin(), times.end(), endTime);

        int l = static_cast<int>(itL - times.begin());
        int r = static_cast<int>(itR - times.begin()) - 1;

        if (l > r) {
            return 0;
        }
        return prefix[r + 1] - prefix[l];
    }
};