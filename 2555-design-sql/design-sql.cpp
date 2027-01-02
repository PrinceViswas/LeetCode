class SQL {
private:
    struct Table {
        int cols = 0;
        int nextId = 1;
        map<int, vector<string>> rows;
    };

    unordered_map<string, Table> tables;

public:
    SQL(vector<string>& names, vector<int>& columns) {
        for (size_t i = 0; i < names.size(); ++i) {
            tables[names[i]].cols = columns[i];
        }
    }

    bool ins(string name, vector<string> row) {
        auto it = tables.find(name);
        if (it == tables.end() || static_cast<int>(row.size()) != it->second.cols) {
            return false;
        }
        Table& t = it->second;
        t.rows[t.nextId++] = move(row);
        return true;
    }

    void rmv(string name, int rowId) {
        auto it = tables.find(name);
        if (it == tables.end()) return;
        it->second.rows.erase(rowId);
    }

    string sel(string name, int rowId, int columnId) {
        auto it = tables.find(name);
        if (it == tables.end()) return "<null>";
        const Table& t = it->second;
        auto rowIt = t.rows.find(rowId);
        if (rowIt == t.rows.end() || columnId < 1 || columnId > t.cols) {
            return "<null>";
        }
        return rowIt->second[columnId - 1];
    }

    vector<string> exp(string name) {
        auto it = tables.find(name);
        if (it == tables.end()) return {};
        vector<string> out;
        for (const auto& [id, row] : it->second.rows) {
            string line = to_string(id);
            for (const string& cell : row) {
                line.push_back(',');
                line += cell;
            }
            out.push_back(move(line));
        }
        return out;
    }
};