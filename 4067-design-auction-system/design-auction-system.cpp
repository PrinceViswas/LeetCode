class AuctionSystem {
private:
    unordered_map<long long, int> bidAmount;          // (itemId, userId) -> current bid
    unordered_map<int, set<pair<int, int>>> itemBids; // itemId -> sorted {amount, userId}

    static long long packKey(int itemId, int userId) {
        return (static_cast<long long>(itemId) << 32) | static_cast<unsigned int>(userId);
    }

public:
    AuctionSystem() {}

    void addBid(int userId, int itemId, int bidAmountVal) {
        long long key = packKey(itemId, userId);
        auto it = bidAmount.find(key);
        if (it != bidAmount.end()) {
            itemBids[itemId].erase({it->second, userId});
            it->second = bidAmountVal;
        } else {
            bidAmount[key] = bidAmountVal;
        }
        itemBids[itemId].insert({bidAmountVal, userId});
    }

    void updateBid(int userId, int itemId, int newAmount) {
        long long key = packKey(itemId, userId);
        int oldAmount = bidAmount[key];
        itemBids[itemId].erase({oldAmount, userId});
        bidAmount[key] = newAmount;
        itemBids[itemId].insert({newAmount, userId});
    }

    void removeBid(int userId, int itemId) {
        long long key = packKey(itemId, userId);
        auto it = bidAmount.find(key);
        if (it == bidAmount.end()) return;
        int amount = it->second;
        bidAmount.erase(it);

        auto& s = itemBids[itemId];
        s.erase({amount, userId});
        if (s.empty()) {
            itemBids.erase(itemId);
        }
    }

    int getHighestBidder(int itemId) {
        auto it = itemBids.find(itemId);
        if (it == itemBids.end() || it->second.empty()) {
            return -1;
        }
        return it->second.rbegin()->second;
    }
};