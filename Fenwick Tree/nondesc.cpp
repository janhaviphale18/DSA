#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void update(int i, int v) {
        for (; i <= n; i += i & -i)
            t[i] = max(t[i], v);
    }
    int query(int i) {
        int best = 0;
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
    int answer = 0;

    for (long long x : a) {
        int r = lower_bound(c.begin(), c.end(), x) - c.begin() + 1;
        int current = bit.query(r) + 1;
        bit.update(r, current);
        answer = max(answer, current);
    }

    cout << "Longest non-decreasing subsequence: "
         << answer << '\n';
    return 0;
}
