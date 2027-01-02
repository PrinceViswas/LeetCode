class TweetCounts {
private:
    unordered_map<string, multiset<int>> tweets;

    static int deltaForFreq(const string& freq) {
        if (freq == "minute") return 60;
        if (freq == "hour") return 3600;
        return 86400; // "day"
    }

public:
    TweetCounts() {}

    void recordTweet(string tweetName, int time) {
        tweets[tweetName].insert(time);
    }

    vector<int> getTweetCountsPerFrequency(string freq, string tweetName, int startTime, int endTime) {
        int delta = deltaForFreq(freq);
        int chunks = (endTime - startTime) / delta + 1;
        vector<int> counts(chunks, 0);

        auto it = tweets.find(tweetName);
        if (it == tweets.end()) {
            return counts;
        }

        const auto& times = it->second;
        for (int i = 0; i < chunks; ++i) {
            long long chunkStart = static_cast<long long>(startTime) + static_cast<long long>(i) * delta;
            long long chunkEnd = min(chunkStart + delta - 1, static_cast<long long>(endTime));

            auto lo = times.lower_bound(static_cast<int>(chunkStart));
            auto hi = times.upper_bound(static_cast<int>(chunkEnd));
            counts[i] = static_cast<int>(distance(lo, hi));
        }

        return counts;
    }
};