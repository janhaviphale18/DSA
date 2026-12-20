#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const long long MOD = 1000000007LL;

struct BIT {
    int n;
    vector<long long> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) {
            t[i] = (t[i] + v) % MOD;
        }
    }
    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s = (s + t[i]) % MOD;
        return s;
    }
};

int main() {
    int n, k;
    cin >> n >> k;
    if (n <= 0 || n > 100000 || k <= 0 || k > 50) return 0;

    vector<long long> a(n), c;
    for (auto &x : a) {
        cin >> x;
        c.push_back(x);
    }

    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    int m = (int)c.size();
    vector<BIT> bits;
    for (int j = 0; j <= k; j++) bits.emplace_back(m);

    for (long long x : a) {
        int r = lower_bound(c.begin(), c.end(), x) - c.begin() + 1;
        for (int len = k; len >= 2; len--) {
            bits[len].add(r, bits[len - 1].sum(r - 1));
        }
        bits[1].add(r, 1);
    }

    cout << "Increasing subsequences of length " << k
         << ": " << bits[k].sum(m) << '\n';
}
