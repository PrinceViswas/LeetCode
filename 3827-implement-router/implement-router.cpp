class Router {
private:
    struct Packet {
        int src;
        int dst;
        int ts;
    };

    struct DestTimestamps {
        vector<int> times;
        size_t head = 0; // index of first active (non-evicted) timestamp
    };

    size_t memoryLimit;
    deque<Packet> q;
    unordered_set<uint64_t> active;
    unordered_map<int, DestTimestamps> destTimes;

    static uint64_t packKey(int src, int dst, int ts) {
        // Fits safely when values are within 20-21 bits; use a custom struct/hash for arbitrary 32-bit ints.
        return (static_cast<uint64_t>(static_cast<uint32_t>(src)) << 42) |
               (static_cast<uint64_t>(static_cast<uint32_t>(dst)) << 21) |
               static_cast<uint64_t>(static_cast<uint32_t>(ts));
    }

    void evictOldest() {
        Packet old = q.front();
        q.pop_front();
        active.erase(packKey(old.src, old.dst, old.ts));

        auto& dt = destTimes[old.dst];
        if (dt.head < dt.times.size() && dt.times[dt.head] == old.ts) {
            ++dt.head;
        }
    }

public:
    Router(int memoryLimit) : memoryLimit(static_cast<size_t>(memoryLimit)) {}

    bool addPacket(int source, int destination, int timestamp) {
        uint64_t key = packKey(source, destination, timestamp);
        if (active.count(key)) {
            return false;
        }
        if (q.size() == memoryLimit) {
            evictOldest();
        }
        q.push_back({source, destination, timestamp});
        active.insert(key);
        destTimes[destination].times.push_back(timestamp);
        return true;
    }

    vector<int> forwardPacket() {
        if (q.empty()) {
            return {};
        }
        Packet pkt = q.front();
        evictOldest();
        return {pkt.src, pkt.dst, pkt.ts};
    }

    int getCount(int destination, int startTime, int endTime) {
        auto it = destTimes.find(destination);
        if (it == destTimes.end()) {
            return 0;
        }
        const auto& dt = it->second;
        auto beginIt = dt.times.begin() + static_cast<ptrdiff_t>(dt.head);
        auto lo = lower_bound(beginIt, dt.times.end(), startTime);
        auto hi = upper_bound(beginIt, dt.times.end(), endTime);
        return static_cast<int>(hi - lo);
    }
};