class TopVotedCandidate {
private:
    vector<int> times;
    vector<int> leaders;

public:
    TopVotedCandidate(vector<int>& persons, vector<int>& times) : times(times) {
        unordered_map<int, int> votes;
        int leader = -1;
        int maxVotes = 0;

        for (size_t i = 0; i < persons.size(); ++i) {
            int p = persons[i];
            int count = ++votes[p];
            if (count >= maxVotes) {
                maxVotes = count;
                leader = p;
            }
            leaders.push_back(leader);
        }
    }

    int q(int t) {
        auto it = upper_bound(times.begin(), times.end(), t);
        int idx = static_cast<int>(it - times.begin()) - 1;
        return leaders[idx];
    }
};