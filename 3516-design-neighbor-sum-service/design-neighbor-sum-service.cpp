class NeighborSum {
private:
    int n;
    vector<vector<int>> grid;
    vector<pair<int, int>> pos;

    int sumDirs(int value, const array<pair<int, int>, 4>& dirs) const {
        auto [r, c] = pos[value];
        int total = 0;
        for (const auto& [dr, dc] : dirs) {
            int nr = r + dr;
            int nc = c + dc;
            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                total += grid[nr][nc];
            }
        }
        return total;
    }

public:
    NeighborSum(vector<vector<int>>& grid)
        : n(static_cast<int>(grid.size())),
          grid(grid),
          pos(n * n) {
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                pos[grid[r][c]] = {r, c};
            }
        }
    }

    int adjacentSum(int value) {
        static constexpr array<pair<int, int>, 4> dirs = {{
            {-1, 0}, {1, 0}, {0, -1}, {0, 1}
        }};
        return sumDirs(value, dirs);
    }

    int diagonalSum(int value) {
        static constexpr array<pair<int, int>, 4> dirs = {{
            {-1, -1}, {-1, 1}, {1, -1}, {1, 1}
        }};
        return sumDirs(value, dirs);
    }
};