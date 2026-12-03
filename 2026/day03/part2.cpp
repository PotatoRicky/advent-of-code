#include "../../common.h"

/*
..#....
....#..
.#....#
...#...
#....#.
..#....
....#..

say we are at (0, 2)
and we have a = 3
b = 1, this should be registered as a square
check (1, 4), (3, 3), (2, 1)
*/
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
            for (int a = 1; a < (n+m); a++) {
                for (int b = 0; b < a; b++) {
                    // ccw next coord
                    // say this means we go a-b left, b down
                    pii coords[3] = {{i+b,j+a-b}, {i+a,j+a-2*b}, {i+a-b,j-b}};
                    bool valid = true;
                    for (auto [x, y] : coords) {
                        if (x < 0 || x >= n || y < 0 || y >= m || grid[x][y] != '#') {
                            valid = false;
                            break;
                        }
                    }
                    if (valid) {
                        res++;
                        // cout << "found square at (" << i << ',' << j << ')' << '\n';
                    }
                }
            }
        }
    }

    cout << res << '\n';

    return 0;
}