#include "../../common.h"

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);
    const static int num_letters = 6;

    int letters[num_letters] = {0};
    unordered_map<char,int> m = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };
    
    for (string prog : lines) {
        fill(begin(letters), end(letters), 0);
        for (char c : prog) {
            letters[m[c]]++;
        }
        for (int i : letters) {
            cout << i << ' ';
        }
        cout << '\n';
        int res = 0;
        int temp = 6;
        int prev = 0;
        while (temp > 0) {
            int idx = temp % num_letters;
            if (letters[idx] == 0) {
                temp--;
                continue;
            }
            res += letters[idx] * num_letters;
            int diff = (prev - idx + num_letters) % num_letters;
            res -= diff;
            prev = idx;
            temp--;
        }
        cout << res << '\n';
    }

    return 0;
}