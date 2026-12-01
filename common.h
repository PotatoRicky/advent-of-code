#pragma once

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vll = vector<long long>;

inline void fast_io() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
}

inline vector<string> read_lines(istream& in = cin) {
    vector<string> lines;
    string line;

    while (getline(in, line)) {
        lines.push_back(line);
    }

    return lines;
}