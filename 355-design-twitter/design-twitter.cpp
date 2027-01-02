class Twitter {
private:
    struct Tweet {
        int time;
        int id;
    };

    int timestamp = 0;
    unordered_map<int, vector<Tweet>> tweets;
    unordered_map<int, unordered_set<int>> following;

    struct HeapNode {
        int time;
        int tweetId;
        int userId;
        int idx; // index in tweets[userId] from back (0 = most recent)

        bool operator<(const HeapNode& other) const {
            return time < other.time; // max-heap by most recent timestamp
        }
    };

public:
    Twitter() {}

    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({++timestamp, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        priority_queue<HeapNode> pq;

        auto pushLatest = [&](int uid) {
            auto it = tweets.find(uid);
            if (it != tweets.end() && !it->second.empty()) {
                const auto& t = it->second.back();
                pq.push({t.time, t.id, uid, static_cast<int>(it->second.size()) - 1});
            }
        };

        pushLatest(userId);
        for (int followeeId : following[userId]) {
            if (followeeId != userId) {
                pushLatest(followeeId);
            }
        }

        vector<int> feed;
        while (!pq.empty() && static_cast<int>(feed.size()) < 10) {
            HeapNode cur = pq.top();
            pq.pop();
            feed.push_back(cur.tweetId);

            if (cur.idx > 0) {
                int nextIdx = cur.idx - 1;
                const auto& t = tweets[cur.userId][nextIdx];
                pq.push({t.time, t.id, cur.userId, nextIdx});
            }
        }

        return feed;
    }

    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) {
            following[followerId].insert(followeeId);
        }
    }

    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};