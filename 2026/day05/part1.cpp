#include "../../common.h"

// inputs are 
// x 7
// x 5
// remove rightmost digit (/= 10)
// change 1s to 9
// change 0s to 2s
// append 9
// append 7
// octal representation
// integer division by 2

set<int> seen;
int total = 0;

int mult(int n, int k) {
    return n * k;
}

int remove_right(int n) {
    return n / 10;
}

// change digits from a to b
int change(int n, int a, int b) {
    if (n == 0) {
        if (a == 0) {
            return b;
        }
        return 0;
    }
    vector<int> digits;
    while (n > 0) {
        digits.push_back(n % 10);
        n /= 10;
    }
    reverse(digits.begin(), digits.end());
    int res = 0;
    for (int d : digits) {
        res *= 10;
        if (d == a) {
            res += b;
        } else {
            res += d;
        }
    }
    return res;
}

int append(int n, int k) {
    return n * 10 + k;
}

int octal(int n) {
    return stoi(format("{:o}", n));
}

int divide(int n, int k) {
    return n / k;
}

void dfs(int curr, int operation) {
    if (!seen.contains(curr)) {
        total += curr;
        seen.insert(curr);
    }
    if (operation == 3) {
        return;
    }
    dfs(mult(curr, 7), operation + 1);
    dfs(mult(curr, 5), operation + 1);
    dfs(remove_right(curr), operation + 1);
    dfs(change(curr, 1, 9), operation + 1);
    dfs(change(curr, 0, 2), operation + 1);
    dfs(append(curr, 9), operation + 1);
    dfs(append(curr, 7), operation + 1);
    dfs(octal(curr), operation + 1);
    dfs(divide(curr, 2), operation + 1);

    // dfs(append(curr, 9), operation + 1);
    // dfs(mult(curr, 9), operation + 1);
    // dfs(divide(curr, 2), operation + 1);
    // dfs(change(curr, 1, 9), operation + 1);
    // dfs(octal(curr), operation + 1);
    // dfs(remove_right(curr), operation + 1);
}

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);
    dfs(0, 0);
    cout << total << '\n';
    return 0;
}