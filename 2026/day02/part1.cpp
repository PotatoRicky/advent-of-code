#include "../../common.h"

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);
    int num_letters = 6;

    unordered_map<char,int> m = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    for (string prog : lines) {
        int res = 0;
        int prev_idx = 0;
        for (char c : prog) {
            int curr_idx = m[c];
            if (curr_idx == prev_idx) {
                res += num_letters;
                continue;
            }
            res += (curr_idx - prev_idx + num_letters) % num_letters;
            prev_idx = curr_idx;
        }

        cout << res << '\n';
    }
}