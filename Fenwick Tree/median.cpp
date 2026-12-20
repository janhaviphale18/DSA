#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, int v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    int sum(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    int kth(int k) {
        int p = 0;
        int step = 1;
        while (step * 2 <= n) step *= 2;
        for (; step; step /= 2) {
            int np = p + step;
            if (np <= n && t[np] < k) {
                p = np;
                k -= t[np];
            }
        }
        return p + 1;
    }
};

int main() {
    int n, w;
    cin >> n >> w;
    if (n <= 0 || w <= 0 || w > n || n > 200000) return 0;

    vector<long long> a(n), c;
    for (auto &x : a) {
        cin >> x;
        c.push_back(x);
    }

    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    BIT bit((int)c.size());

    auto rankOf = [&](long long x) {
        return (int)(lower_bound(c.begin(), c.end(), x) - c.begin()) + 1;
    };

    for (int i = 0; i < w; i++) bit.add(rankOf(a[i]), 1);

    for (int i = w - 1; i < n; i++) {
        int r = bit.kth((w + 1) / 2);
        cout << c[r - 1] << '\n';

        if (i + 1 < n) {
            bit.add(rankOf(a[i - w + 1]), -1);
            bit.add(rankOf(a[i + 1]), 1);
        }
    }
}
