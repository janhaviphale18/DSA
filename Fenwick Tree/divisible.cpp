#include <iostream>
#include <vector>
#include <algorithm>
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

    if (!cin || n <= 0 || n > 200000 || k <= 0) return 0;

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

    for (long long x : prefix) {
        int r = lower_bound(coords.begin(), coords.end(), x) - coords.begin() + 1;
        answer += bit.sum(r);
        bit.add(r);
    }

    cout << "Subarrays with sum divisible by k: "
         << answer << '\n';
    return 0;
}
