#include "../../common.h"

vector<vector<string>> grids;
pii directions[4] = {
    {-1, 0},
    {1, 0},
    {0, 1},
    {0, -1}
};

bool valid(vector<string>& grid, int x, int y) {
    int n = grid.size(), m = grid[0].size();
    if (x < 0 || x >= n || y < 0 || y >= m) {
        return false;
    } else if (grid[x][y] == '#') {
        return false;
    }
    return true;
}
int bfs(vector<string>& grid, int x, int y) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    queue<pii> q;
    q.emplace(x, y);
    visited[x][y] = true;
    int steps = 0;
    while (!q.empty()) {
        steps++;
        int k = q.size();
        while (k--) {
            auto [x, y] = q.front();
            q.pop();
            for (auto [dx, dy] : directions) {
                if (valid(grid, x+dx, y+dy) && !visited[x+dx][y+dy]) {
                    if (grid[x+dx][y+dy] == 'S') {
                        return steps;
                    }
                    q.emplace(x+dx, y+dy);
                    visited[x+dx][y+dy] = true;
                }
            }
        }
    }
    return -1;
}

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);
    
    vector<string> g;
    for (auto& l : lines) {
        if (l.empty()) {
            if (!g.empty()) {
                grids.push_back(g);
                g.clear();
            }
        } else {
            g.push_back(l);
        }
    }

    if (!g.empty()) {
        grids.push_back(g);
    }

    ll res = 1;
    for (auto grid : grids) {
        int total = 0;
        int n = grid.size(), m = grid[0].size();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '@') {
                    total += bfs(grid, i, j);
                }
            }
        }
        res *= total;
    }

    cout << res << '\n';

    return 0;
}