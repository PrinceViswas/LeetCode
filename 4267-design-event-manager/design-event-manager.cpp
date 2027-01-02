class EventManager {
private:
    unordered_map<int, int> priorityOf; // eventId -> current priority
    set<pair<int, int>> active;         // {-priority, eventId}

public:
    EventManager(vector<vector<int>>& events) {
        for (const auto& e : events) {
            int eventId = e[0];
            int priority = e[1];
            priorityOf[eventId] = priority;
            active.insert({-priority, eventId});
        }
    }

    void updatePriority(int eventId, int newPriority) {
        auto it = priorityOf.find(eventId);
        if (it == priorityOf.end()) return;

        int oldPriority = it->second;
        active.erase({-oldPriority, eventId});
        it->second = newPriority;
        active.insert({-newPriority, eventId});
    }

    int pollHighest() {
        if (active.empty()) return -1;

        auto firstIt = active.begin();
        int eventId = firstIt->second;
        active.erase(firstIt);
        priorityOf.erase(eventId);
        return eventId;
    }
};