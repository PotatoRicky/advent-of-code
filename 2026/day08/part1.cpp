#include "../../common.h"

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);

    string s = lines[0];
    int start = stoi(lines[1]);
    int length = stoi(lines[2]);
    int idx = 0;
    while ((int)s.size() < start + length - 1) {
        int extra_len = idx + 1;
        for (int i = idx + extra_len - 1; i >= idx; i--) {
            s.push_back(s[i]);
        }
        idx++;  
    }

    cout << s.substr(start - 1, length);
    return 0;
}