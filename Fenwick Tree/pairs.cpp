#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

struct BIT {
    int n;
    vector<long long> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i) {
        for (; i <= n; i += i & -i) t[i]++;
    }
    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int main() {
    int n;
    long long k;
    cin >> n >> k;

    if (!cin || n <= 0 || n > 200000 || k < 0) return 0;

    vector<long long> a(n), c;
    for (auto& x : a) {
        cin >> x;
        if (!cin) return 0;
        c.push_back(x);
    }

    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    BIT bit((int)c.size());
    long long answer = 0;

    for (long long x : a) {
        long long low = (k > 0 && x < numeric_limits<long long>::min() + k)
                        ? numeric_limits<long long>::min() : x - k;

        long long high = (k > 0 && x > numeric_limits<long long>::max() - k)
                         ? numeric_limits<long long>::max() : x + k;

        int left = lower_bound(c.begin(), c.end(), low) - c.begin();
        int right = upper_bound(c.begin(), c.end(), high) - c.begin();

        answer += bit.sum(right) - bit.sum(left);

        int r = lower_bound(c.begin(), c.end(), x) - c.begin() + 1;
        bit.add(r);
    }

    cout << "Pairs with absolute difference <= k: "
         << answer << '\n';
    return 0;
}
