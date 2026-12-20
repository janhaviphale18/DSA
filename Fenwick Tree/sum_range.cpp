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
    long long low, high;
    cin >> n >> low >> high;
    if (n <= 0 || n > 200000 || low > high) return 0;

    vector<long long> p(n + 1, 0), c;
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        p[i] = p[i - 1] + x;
    }

    for (long long x : p) {
        c.push_back(x);
        c.push_back(x - low);
        c.push_back(x - high);
    }

    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    BIT bit((int)c.size());
    auto rankOf = [&](long long x) {
        return (int)(lower_bound(c.begin(), c.end(), x) - c.begin()) + 1;
    };

    long long ans = 0;
    bit.add(rankOf(p[0]), 1);

    for (int i = 1; i <= n; i++) {
        int left = (int)(lower_bound(c.begin(), c.end(), p[i] - high) - c.begin());
        int right = (int)(upper_bound(c.begin(), c.end(), p[i] - low) - c.begin());
        ans += bit.sum(right) - bit.sum(left);
        bit.add(rankOf(p[i]), 1);
    }

    cout << "Subarrays with sum in range: " << ans << '\n';
}
