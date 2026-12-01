#include "../../common.h"

int main() {
    fast_io();
    ifstream file("input.txt");
    auto lines = read_lines(file);

    unordered_map<int,int> m;
    for (auto l : lines) {
        m[stoi(l)]++;
    }
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    for (auto [key, cnt] : m) {
        pq.emplace(cnt, key);
    }
    ll res = 1;
    int num = 3;
    while (!pq.empty() && num--) {
        res *= pq.top().second;
        pq.pop();
    }
    cout << res << '\n';
}