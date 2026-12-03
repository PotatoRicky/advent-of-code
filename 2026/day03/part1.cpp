#include "../../common.h"

int main() {
    ifstream file("input.txt");
    auto grid = read_lines(file);

    int n = grid.size(), m = grid[0].size();

    int res = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] != '#') {
                continue;
            }
            for (int k = 1; k < min(n-i, m-j); k++) {
                if (grid[i+k][j] == '#' && grid[i][j+k] == '#' && grid[i+k][j+k] == '#') {
                    res++;
                }
            }
        }
    }

    cout << res << '\n';

    return 0;
}