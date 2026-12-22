#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<long long> tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void update(int i) {
        for (; i <= n; i += i & -i) tree[i]++;
    }

    long long query(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
};

int main() {
    int n;
    long long k, target;

    cin >> n >> k >> target;

    if (!cin || n <= 0 || n > 200000 || k <= 0) return 0;

    target %= k;
    if (target < 0) target += k;

    vector<long long> prefix(n + 1, 0), coords;

    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;

        if (!cin) return 0;

        long long rem = x % k;
        if (rem < 0) rem += k;

        prefix[i] = (long long)(((__int128)prefix[i - 1] + rem) % k);
    }

    coords = prefix;
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    BIT bit((int)coords.size());
    long long answer = 0;

    for (long long current : prefix) {
        long long needed = current - target;
        if (needed < 0) needed += k;

        int rank = lower_bound(
            coords.begin(), coords.end(), needed
        ) - coords.begin() + 1;

        answer += bit.query(rank) - bit.query(rank - 1);

        int currentRank = lower_bound(
            coords.begin(), coords.end(), current
        ) - coords.begin() + 1;

        bit.update(currentRank);
    }

    cout << "Subarrays with remainder " << target
         << ": " << answer << '\n';

    return 0;
}
