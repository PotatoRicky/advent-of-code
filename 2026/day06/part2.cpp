#include "../../common.h"

unordered_map<int, vector<int>> adj_list;
vector<int> corners;
int total;

pii coords[4] = {{-1, -1}, {47, 30}, {29, 59}, {56, 35}};

int get_diag(int c, int target) {
    queue<int> q;
    set<int> seen;
    q.emplace(c);
    seen.insert(c);
    int curr_diag = 0;
    while (!q.empty()) {
        curr_diag++;
        // take front of queue
        int n = q.size();
        while (n--) {
            int u = q.front();
            q.pop();
            // check the adjacent IDs, making up diag curr_diag
            for (auto nxt : adj_list[u]) {
                if (nxt == target) {
                    return curr_diag;
                }
                if (!seen.contains(nxt)) {
                    seen.insert(nxt);
                    q.emplace(nxt);
                }
            }
        }
    }
    return -1;
}

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);

    for (auto l : lines) {
        replace(l.begin(), l.end(), '-', ' ');
        replace(l.begin(), l.end(), ',', ' ');
        stringstream ss(l);
        int u, v;
        ss >> u;
        while (ss >> v) {
            adj_list[u].push_back(v);
            adj_list[v].push_back(u);
        }
    }

    total = adj_list.size();
    cout << "total: " << total << '\n';
    for (auto [key, adj] : adj_list) {
        if (adj.size() == 2) {
            corners.push_back(key);
        }
    }

    int lim = sqrt(total) - 1;
    int bl = -1, br = -1;

    for (int c : corners) {
        int d1 = get_diag(c, 1);
        int d2 = get_diag(c, 2);
        int d3 = get_diag(c, 3);

        // 11 is the diagonal difference from coord[1] and coord[2]
        if (d2 - d1 == 11 && d3 - d1 == 14) {
            bl = c;
        } else if (d2 - d1 == 47 && d3 - d1 == -4) {
            br = c;
        }
    }

    int d_bl = get_diag(bl, 1);
    int d_br = get_diag(br, 1);

    int base_x = 47 - (d_bl - d_br + lim) / 2;
    int base_y = 77 - d_bl - base_x;

    int bl_diag = get_diag(bl, 2026);
    int br_diag = get_diag(br, 2026);

    int x = (bl_diag - br_diag + lim) / 2;
    int y = bl_diag - x;

    cout << x + base_x << ',' << y + base_y << '\n';

    return 0;
}