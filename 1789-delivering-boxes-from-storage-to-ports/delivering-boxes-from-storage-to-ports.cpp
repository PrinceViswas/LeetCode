class Solution {
public:
    int boxDelivering(vector<vector<int>>& boxes, int portsCount, int maxBoxes, int maxWeight) {
        int n = static_cast<int>(boxes.size());
        vector<long long> prefWeight(n + 1, 0);
        vector<int> prefDiff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            prefWeight[i + 1] = prefWeight[i] + boxes[i][1];
            if (i > 0) {
                prefDiff[i + 1] = prefDiff[i] + (boxes[i][0] != boxes[i - 1][0] ? 1 : 0);
            }
        }

        vector<int> dp(n + 1, 0);
        deque<int> dq;
        dq.push_back(0);

        for (int i = 0; i < n; ++i) {
            // 1. Evict indices that violate maxBoxes or maxWeight.
            while (!dq.empty() && (i - dq.front() + 1 > maxBoxes ||
                                   prefWeight[i + 1] - prefWeight[dq.front()] > maxWeight)) {
                dq.pop_front();
            }

            // 2. Best transition from the front of the deque.
            int bestLeft = dq.front();
            dp[i + 1] = dp[bestLeft] + (prefDiff[i + 1] - prefDiff[bestLeft + 1]) + 2;

            // 3. Maintain deque in non-decreasing order of (dp[idx] - prefDiff[idx + 1]).
            int nextIdx = i + 1;
            if (nextIdx < n) {
                long long nextCost = dp[nextIdx] - prefDiff[nextIdx + 1];
                while (!dq.empty()) {
                    int backIdx = dq.back();
                    long long backCost = dp[backIdx] - prefDiff[backIdx + 1];
                    if (nextCost <= backCost) {
                        dq.pop_back();
                    } else {
                        break;
                    }
                }
                dq.push_back(nextIdx);
            }
        }

        return dp[n];
    }
};