class Solution {
public:
    int maximumRobots(vector<int>& chargeTimes, vector<int>& runningCosts, long long budget) {
        int n = static_cast<int>(chargeTimes.size());
        deque<int> dq; // indices in decreasing order of chargeTimes
        long long runSum = 0;
        int left = 0, ans = 0;

        for (int right = 0; right < n; ++right) {
            runSum += runningCosts[right];
            while (!dq.empty() && chargeTimes[dq.back()] <= chargeTimes[right]) {
                dq.pop_back();
            }
            dq.push_back(right);

            while (left <= right) {
                long long k = right - left + 1;
                long long cost = static_cast<long long>(chargeTimes[dq.front()]) + k * runSum;
                if (cost <= budget) break;
                if (dq.front() == left) dq.pop_front();
                runSum -= runningCosts[left];
                ++left;
            }
            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};