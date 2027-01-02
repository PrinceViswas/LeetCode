class SubrectangleQueries {
private:
    vector<vector<int>> grid;

public:
    SubrectangleQueries(vector<vector<int>>& rectangle) : grid(rectangle) {}

    void updateSubrectangle(int row1, int col1, int row2, int col2, int newValue) {
        for (int r = row1; r <= row2; ++r) {
            fill(grid[r].begin() + col1, grid[r].begin() + col2 + 1, newValue);
        }
    }

    int getValue(int row, int col) {
        return grid[row][col];
    }
};