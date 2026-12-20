#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<long long> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void update(int i, long long v) {
        for (; i <= n; i += i & -i)
            t[i] = max(t[i], v);
    }
    long long query(int i) {
        long long best = 0;
        for (; i > 0; i -= i & -i)
            best = max(best, t[i]);
        return best;
    }
};

int main() {
    int n;
    cin >> n;
    if (!cin || n <= 0 || n > 200000) return 0;

    vector<long long> a(n), c;
    for (auto& x : a) {
        cin >> x;
        c.push_back(x);
    }

    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    BIT bit((int)c.size());
    long long answer = a[0];

    for (long long x : a) {
        int r = lower_bound(c.begin(), c.end(), x) - c.begin() + 1;
        long long current = max(x, bit.query(r - 1) + x);
        bit.update(r, current);
        answer = max(answer, current);
    }

    cout << "Maximum sum increasing subsequence: "
         << answer << '\n';
    return 0;
}
