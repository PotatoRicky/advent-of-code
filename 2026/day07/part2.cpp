#include "../../common.h"

unordered_map<string, pii> coords;
unordered_map<string, vector<vector<string>>> dist;
unordered_map<string, pair<string,string>> between;
unordered_set<string> visited;

pii get_coord(string s) {
    visited.insert(s);
    if (coords.contains(s)) {
        return coords[s];
    }
    if (dist.contains(s)) {
        for (auto v : dist[s]) {
            string dx = v[0], dy = v[1], from = v[2];
            if (visited.contains(from)) {
                continue;
            }
            visited.insert(from);
            int dxi = stoi(dx.substr(1));
            int dyi = stoi(dy.substr(1));
            auto [x, y] = get_coord(from);
            x = (dx[0] == '+') ? x + dxi : x - dxi;
            y = (dy[0] == '+') ? y + dyi : y - dyi;
            return {x, y};
        }
    }
    auto [a, b] = between[s];
    auto [x1, y1] = get_coord(a);
    auto [x2, y2] = get_coord(b);
    return {(x1+x2)/2, (y1+y2)/2};
}

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);

    for (auto l : lines) {
        replace(l.begin(), l.end(), ',', ' ');
        stringstream ss(l);
        string start, is, type;
        ss >> start >> is >> type;
        if (type == "at") {
            int x, y;
            ss >> x >> y;
            coords[start] = {x, y};
        } else if (type == "between") {
            string c1, a, c2;
            ss >> c1 >> a >> c2;
            between[start] = {c1, c2};
        } else {
            string x_dist = type;
            string y_dist, f, from;
            ss >> y_dist >> f >> from;
            dist[start].push_back({x_dist, y_dist, from});
            y_dist = (y_dist[0] == '+') ? '-' + y_dist.substr(1) : '+' + y_dist.substr(1);
            x_dist = (x_dist[0] == '+') ? '-' + x_dist.substr(1) : '+' + x_dist.substr(1);
            dist[from].push_back({x_dist, y_dist, start});
        }
    }

    auto [rx, ry] = get_coord("X");
    cout << rx << ',' << ry << '\n';

    return 0;
}