#include "../../common.h"

// follow the neighbours for k iterations
void propagate(int start, unordered_map<int, int>& m, unordered_map<int, vi>& adj_list, int k) {
    // use a queue
    set<int> seen;
    queue<int> q;
    q.emplace(start);
    seen.insert(start);
    while (k--) {
        int n = q.size();
        while (n--) {
            int curr = q.front();
            q.pop();
            for (int nxt : adj_list[curr]) {
                if (!seen.contains(nxt)) {
                    seen.insert(nxt);
                    q.emplace(nxt);
                }
            }
        }
    }
    while (!q.empty()) {
        m[q.front()]++;
        q.pop();
    }
}

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);

    // count how many neighbours for id i
    unordered_map<int, vector<int>> adj_list;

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

    vector<int> corners;
    int total = adj_list.size();

    for (auto [key, adj] : adj_list) {
        if (adj.size() == 2) {
            corners.push_back(key);
        }
        // cout << key << ' ' << adj.size() << '\n';
    }

    int num_diag = sqrt(total) - 1;
    // cout << "num_diag " << num_diag << '\n';
    unordered_map<int, int> cnt;
    for (int c : corners) {
        propagate(c, cnt, adj_list, num_diag);
    }

    for (auto [key, val] : cnt) {
        // cout << key << ' ' << val << '\n';
        if (val == 4) {
            cout << key << '\n';
            break;
        }
    }

    return 0;
}