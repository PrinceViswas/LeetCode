class Solution {
public:
    int bestClosingTime(string customers) {
        int penalty = 0;
        for (char c : customers) {
            if (c == 'Y') ++penalty;
        }

        int bestPenalty = penalty;
        int bestHour = 0;

        for (int i = 0; i < static_cast<int>(customers.size()); ++i) {
            if (customers[i] == 'Y') --penalty;
            else ++penalty;

            if (penalty < bestPenalty) {
                bestPenalty = penalty;
                bestHour = i + 1;
            }
        }
        return bestHour;
    }
};