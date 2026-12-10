#include "../../common.h"

vector<string> grid;

bool valid(int x, int y) {
    int n = grid.size(), m = grid[0].size();
    if (x < 0 || x >= n) {
        return false;
    }
    if (y < 0 || y >= m) {
        return false;
    }
    if (grid[x][y] == '#') {
        return false;
    }
    return true;
}

// check if grid[x][y] is going down
bool down(int x, int y) {
    if (!valid(x, y)) {
        return false;
    }
    if (grid[x][y] == '|' || grid[x][y] == 'F' || grid[x][y] == '7') {
        return true;
    }
    return false;
}

bool up(int x, int y) {
    if (!valid(x, y)) {
        return false;
    }
    if (grid[x][y] == '|' || grid[x][y] == 'L' || grid[x][y] == 'J') {
        return true;
    }
    return false;
}

bool left(int x, int y) {
    if (!valid(x, y)) {
        return false;
    }
    if (grid[x][y] == '-' || grid[x][y] == '7' || grid[x][y] == 'J') {
        return true;
    }
    return false;
}

bool right(int x, int y) {
    if (!valid(x, y)) {
        return false;
    }
    if (grid[x][y] == '-' || grid[x][y] == 'F' || grid[x][y] == 'L') {
        return true;
    }
    return false;
}

int connection(int x, int y, bool connects) {
    if (!valid(x, y)) {
        return -1;
    }
    if (grid[x][y] == '.') {
        return 0;
    }
    return connects ? 1 : -1;
}

char check_pipe(int x, int y) {
    int u = connection(x-1, y, down(x-1, y));
    int d = connection(x+1, y, up(x+1, y));
    int l = connection(x, y-1, right(x, y-1));
    int r = connection(x, y+1, left(x, y+1));

    // Vertical
    if ((u == 1 && d == 1) || (l == -1 && r == -1)) {
        return '|';
    }

    // Horizontal
    if ((l == 1 && r == 1) || (u == -1 && d == -1)) {
        return '-';
    }

    // F: down and right
    if ((d == 1 && r == 1) || (u == -1 && l == -1)) {
        return 'F';
    }

    // 7: down and left
    if ((d == 1 && l == 1) || (u == -1 && r == -1)) {
        return '7';
    }

    // L: up and right
    if ((u == 1 && r == 1) || (d == -1 && l == -1)) {
        return 'L';
    }

    // J: up and left
    if ((u == 1 && l == 1) || (d == -1 && r == -1)) {
        return 'J';
    }

    return '.';
}

int get_value(int x, int y) {
    char c = grid[x][y];
    if (c == '|') {
        return 2;
    } else if (c == '-') {
        return 3;
    } else if (c == 'F') {
        return 5;
    } else if (c == '7') {
        return 7;
    } else if (c == 'L') {
        return 11;
    } else if (c == 'J') {
        return 13;
    }
    return 0;
}

int main() {
    ifstream file("example.txt");
    grid = read_lines(file);
    int n = grid.size(), m = grid[0].size();

    int changed = 0;
    while (true) {
        changed = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] != '.') {
                    continue;
                }
                char c = check_pipe(i, j);
                if (c != '.') {
                    grid[i][j] = c;
                    changed++;
                }
            }
        }
        if (changed == 0) {
            break;
        }
    }

    for (auto s : grid) {
        cout << s << '\n';
    }

    ll res = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            ll mult = 1 + i + 1000 * j;
            res += mult * get_value(i, j);
        }
    }

    cout << res << '\n';

    return 0;
}