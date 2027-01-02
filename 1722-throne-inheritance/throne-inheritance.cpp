class ThroneInheritance {
private:
    string king;
    unordered_map<string, vector<string>> children;
    unordered_set<string> dead;

    void dfs(const string& person, vector<string>& order) const {
        if (dead.find(person) == dead.end()) {
            order.push_back(person);
        }
        auto it = children.find(person);
        if (it != children.end()) {
            for (const string& child : it->second) {
                dfs(child, order);
            }
        }
    }

public:
    ThroneInheritance(string kingName) : king(move(kingName)) {}

    void birth(string parentName, string childName) {
        children[parentName].push_back(move(childName));
    }

    void death(string name) {
        dead.insert(move(name));
    }

    vector<string> getInheritanceOrder() const {
        vector<string> order;
        dfs(king, order);
        return order;
    }
};