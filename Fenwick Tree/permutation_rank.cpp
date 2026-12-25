#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const long long MOD = 1000000007LL;

struct Fenwick {
    int n;
    vector<int> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void update(int i, int value) {
        while (i <= n) {
            bit[i] += value;
            i += i & -i;
        }
    }

    int query(int i) const {
        int result = 0;
        while (i > 0) {
            result += bit[i];
            i -= i & -i;
        }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cout << "Enter permutation size: ";
    if (!(cin >> n) || n < 1 || n > 1000000) {
        cout << "Invalid input.\n";
        return 1;
    }

    vector<int> p(n);
    vector<bool> seen(n + 1, false);

    cout << "Enter permutation of numbers 1 to n: ";
    for (int &x : p) {
        if (!(cin >> x) || x < 1 || x > n || seen[x]) {
            cout << "Invalid permutation.\n";
            return 1;
        }
        seen[x] = true;
    }

    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; ++i)
        fact[i] = fact[i - 1] * i % MOD;

    Fenwick bit(n);
    for (int i = 1; i <= n; ++i)
        bit.update(i, 1);

    long long rank = 1;

    for (int i = 0; i < n; ++i) {
        int smaller = bit.query(p[i] - 1);
        rank = (rank + smaller * fact[n - i - 1]) % MOD;
        bit.update(p[i], -1);
    }

    cout << "1-based permutation rank modulo " << MOD << ": "
         << rank << '\n';

    return 0;
}
