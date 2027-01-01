class Solution {
public:
    int maxConsecutiveAnswers(string answerKey, int k) {
        auto bestFor = [&](char target) -> int {
            int left = 0, flips = 0, best = 0;
            for (int right = 0; right < static_cast<int>(answerKey.size()); ++right) {
                if (answerKey[right] != target) ++flips;
                while (flips > k) {
                    if (answerKey[left] != target) --flips;
                    ++left;
                }
                best = max(best, right - left + 1);
            }
            return best;
        };
        return max(bestFor('T'), bestFor('F'));
    }
};