#include "../../common.h"

string s;
// the core idea is to trace back a certain letter to its origin
// say we start with index k
// how do we find out what step k is from?
// well we know that the original string has length l
// then the next has l + 1, then l + 1 + 2 ...
// so the length after m steps is l + 1 + 2 + ... + m = l + m(m+1)/2
// so if we have k, we need to find what m is such that the total is L_m <= k < L_m+1
// we solve using quadratic formula
// m^2 + m - 2(k-l) < 0
// ok so now we have m, we know that the previous step had l + m(m+1)/2 terms
// and the current step, k is the k - l - m(m+1)/2 th term added
// now the new copied substring occupies m-1 to 2m-2 inclusive
// so we need 2m-2 - k - l - m(m+1)/2

ll get_index(ll k) {
    ll l = s.size();

    if (k < l) {
        return k;
    }

    ll m = (sqrtl(1 + 8.0L * (k-l)) - 1) / 2 + 1;

    ll prev_len = l + m*(m-1)/2;
    ll offset = k - prev_len;
    ll prev_idx = 2*m - 2 - offset;

    return get_index(prev_idx);
}

int main() {
    ifstream file("input.txt");
    auto lines = read_lines(file);

    s = lines[0];
    int start = stoi(lines[1]);
    int length = stoi(lines[2]);

    for (int i = start; i < start + length; i++) {
        cout << s[get_index((ll)1e14 + i-1)];
    }

    return 0;
}