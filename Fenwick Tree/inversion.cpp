#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<long long> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int main() {
    int n;
    cin >> n;
    if (n <= 0 || n > 200000) return 0;

    vector<long long> a(n), c;
    for (auto &x : a) {
        cin >> x;
        c.push_back(x);
    }

    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    BIT bit((int)c.size());
    long long ans = 0;

    for (int i = n - 1; i >= 0; i--) {
        int r = lower_bound(c.begin(), c.end(), a[i]) - c.begin() + 1;
        ans += bit.sum(r - 1);
        bit.add(r, 1);
    }

    cout << "Inversion count: " << ans << '\n';
}
