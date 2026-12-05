#include "../../common.h"

bool qm_start(string& s, int start, int k) {
    int n = s.size();
    char seen = s[start];
    if (seen != '?') {
        return false;
    }
    for (int i = start + k; i < n; i += k) {
        if (s[i] != '?') {
            if (seen != '?') {
                if (s[i] != seen) {
                    return false;
                }
            } else {
                seen = s[i];
            }
        }
    }
    return true;
}

bool normal_start(string& s, int start, int k) {
    int n = s.size();
    char match = s[start];
    for (int i = start + k; i < n; i += k) {
        if (s[i] != '?' && s[i] != match) {
            return false;
        }
    }
    return true;
}

// take in a string and a multiple k, and see if every k indices matches
// look at all starting indices from 0 to k-1;
// if its a question mark
bool compute_string(string& s, int k) {
    int n = s.size();
    if (k == n) {
        return true;
    }
    for (int start = 0; start < k; start++) {
        if (s[start] == '?') {
            if (!qm_start(s, start, k)) {
                return false;
            }
        } else {
            if (!normal_start(s, start, k)) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);

    int total = 0;

    for (string s : lines) {
        int n = s.size();
        for (int k = 1; k <= n; k++) {
            if (compute_string(s, k)) {
                total += k;
                break;
            }
        }
    }

    cout << total << '\n';

    return 0;
}