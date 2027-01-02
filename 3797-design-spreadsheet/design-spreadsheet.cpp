class Spreadsheet {
private:
    vector<vector<int>> grid;

    pair<int, int> parseCell(const string& cell) const {
        int col = cell[0] - 'A';
        int row = stoi(cell.substr(1));
        return {row, col};
    }

    int evalOperand(const string& token) const {
        if (!token.empty() && isalpha(static_cast<unsigned char>(token[0]))) {
            auto [row, col] = parseCell(token);
            return grid[row][col];
        }
        return stoi(token);
    }

public:
    Spreadsheet(int rows) : grid(rows + 1, vector<int>(26, 0)) {}

    void setCell(string cell, int value) {
        auto [row, col] = parseCell(cell);
        grid[row][col] = value;
    }

    void resetCell(string cell) {
        auto [row, col] = parseCell(cell);
        grid[row][col] = 0;
    }

    int getValue(string formula) {
        size_t plusPos = formula.find('+');
        string left = formula.substr(1, plusPos - 1);
        string right = formula.substr(plusPos + 1);
        return evalOperand(left) + evalOperand(right);
    }
};