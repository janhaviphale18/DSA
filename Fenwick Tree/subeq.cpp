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
    long long target;
    cin >> n >> target;
    if (n <= 0 || n > 200000) return 0;

    vector<long long> prefix(n + 1, 0), coords;
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        prefix[i] = prefix[i - 1] + x;
    }

    for (long long x : prefix) {
        coords.push_back(x);
        coords.push_back(x - target);
    }

    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    BIT bit((int)coords.size());
    auto rankOf = [&](long long x) {
        return (int)(lower_bound(coords.begin(), coords.end(), x) - coords.begin()) + 1;
    };

    long long answer = 0;
    bit.add(rankOf(prefix[0]), 1);

    for (int i = 1; i <= n; i++) {
        int r = rankOf(prefix[i] - target);
        answer += bit.sum(r) - bit.sum(r - 1);
        bit.add(rankOf(prefix[i]), 1);
    }

    cout << "Subarrays with sum equal to target: " << answer << '\n';
}
