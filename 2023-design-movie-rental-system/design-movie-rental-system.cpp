class MovieRentingSystem {
private:
    unordered_map<int, set<pair<int, int>>> available; // movie -> {price, shop}
    unordered_map<long long, int> priceMap;             // (shop, movie) -> price
    set<tuple<int, int, int>> rented;                   // {price, shop, movie}

    static long long key(int shop, int movie) {
        return (static_cast<long long>(shop) << 32) | static_cast<unsigned int>(movie);
    }

public:
    MovieRentingSystem(int n, vector<vector<int>>& entries) {
        for (const auto& e : entries) {
            int shop = e[0], movie = e[1], price = e[2];
            available[movie].insert({price, shop});
            priceMap[key(shop, movie)] = price;
        }
    }

    vector<int> search(int movie) {
        vector<int> res;
        auto it = available.find(movie);
        if (it == available.end()) return res;
        for (const auto& [price, shop] : it->second) {
            res.push_back(shop);
            if (res.size() == 5) break;
        }
        return res;
    }

    void rent(int shop, int movie) {
        int price = priceMap[key(shop, movie)];
        available[movie].erase({price, shop});
        rented.insert({price, shop, movie});
    }

    void drop(int shop, int movie) {
        int price = priceMap[key(shop, movie)];
        rented.erase({price, shop, movie});
        available[movie].insert({price, shop});
    }

    vector<vector<int>> report() {
        vector<vector<int>> res;
        for (const auto& [price, shop, movie] : rented) {
            res.push_back({shop, movie});
            if (res.size() == 5) break;
        }
        return res;
    }
};